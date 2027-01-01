"""Generate the BlackWhite dictionary from scripts only. Run from the repo root."""
from pathlib import Path
import xml.etree.ElementTree as ET

from maps import MAPS, dds
from schema import TEXTURE_FLAGS, build_xml, kf

OUT = Path('dist/ptfx')
ICE, WHITE = (.74, .88, 1), (.96, .99, 1)
EARTH = (.53, .43, .32)


def curve(node, name, frames):
    prop = next(k for k in node.iter() if k.findtext('Name') == name)
    keys = prop.find('Keyframes')
    keys.clear()
    prev = None
    for at, values in frames:
        mult = 0 if prev is None else 1/(at-prev)
        keys.append(ET.fromstring(kf(at, mult, *values)))
        prev = at


def behaviour(kind, slot, unk, fields):
    item = ET.Element('Item')
    ET.SubElement(item, 'Type', value=kind)
    for k, v in fields.items():
        ET.SubElement(item, 'Unknown'+k, value=str(v))
    prop = ET.SubElement(item, 'KeyframeProperty0')
    ET.SubElement(prop, 'Name').text = slot
    ET.SubElement(prop, 'Unknown6C', value=str(unk))
    ET.SubElement(prop, 'Keyframes')
    return item


class Dictionary:
    def __init__(self):
        self.root = ET.Element('ParticleEffectsList')
        ET.SubElement(self.root, 'Name').text = 'blackwhitefx'
        self.effects, self.emitters, self.particles, _, self.textures = (
            ET.SubElement(self.root, k+'Dictionary')
            for k in ('EffectRule', 'EmitterRule', 'ParticleRule', 'Drawable', 'Texture'))
        self.used = set()
        self.by_name = {}

    def add(self, name, tex, *, life, rate, size, alpha, color=WHITE, tint=None,
            radius=.008, speed=0, rise=.3, spin=0, gravity=0, glow=0, noise=0,
            scale=(.68, 1.15, 1.56), burst=0, track=0, distance=0, flat=False,
            layer='', style='lit'):
        # The schema supplies Legacy data types, fixed arrays and format flags.
        # All effect events, fields, curves and DDS payloads are authored here.
        n = MAPS[tex]
        key, image = 'bw_'+name, 'bw_'+tex
        root = ET.fromstring(build_xml(key, image, color, life, size, rate, speed, radius,
                              tex_w=n, tex_h=n, tex_mips=n.bit_length()-2, rise=rise,
                              accel=gravity, spin=spin, noise=noise, emissive=glow))
        rule = root.find('EffectRuleDictionary/Item')
        em = root.find('EmitterRuleDictionary/Item')
        part = root.find('ParticleRuleDictionary/Item')
        if tex not in self.used:
            texture = root.find('TextureDictionary/Item')
            texture.find('UsageFlags').text = TEXTURE_FLAGS[n, n]
            self.textures.append(texture)
            self.used.add(tex)
        if layer:
            parent, duration = self.by_name[layer]
            assert duration == burst
            parent.find('EventEmitters').append(rule.find('EventEmitters/Item'))
        else:
            assert name not in self.by_name
            self.by_name[name] = rule, burst
            self.effects.append(rule)
        if burst:
            rule.find('Unknown50').set('value', '0')
            for k in ('PlaybackDelay', 'PlaybackDelayModifier'):
                rule.find(k).set('value', str(burst))
            # Continuous over one short emission window, then let the cloud disperse.
            curve(em, 'ptxEmitterRule:m_spawnRateOverTimeKFP',
                  [(0, (rate, rate)), (.48, (.74*rate, .74*rate)), (1, (0, 0))])
        if flat:
            # Thin ground layer, broader destination. Throw grit away from the contact.
            curve(em, 'ptxCreationDomain:m_sizeOuterKFP', [(0, (radius, radius, .022))])
            curve(em, 'ptxCreationDomain:m_positionKFP', [(0, (0, 0, .055))])
            curve(em, 'ptxTargetDomain:m_sizeOuterKFP', [(0, (radius*3, radius*3, rise*.4))])
        if distance:
            curve(em, 'ptxEmitterRule:m_spawnRateOverDistKFP', [(0, (distance, distance))])
        if gravity:
            curve(em, 'ptxEmitterRule:m_accnScalarKFP', [(0, (100, 100))])
        shapes = part.find('Behaviours')
        if track:
            slot = 'ptxu_MatrixWeight:m_mtxWeightKFP'
            shapes.insert(1, behaviour('MatrixWeight', slot, 23040, {'C0': 1}))
            curve(part, slot, [(0, (track, track))])
            curve(em, 'ptxEmitterRule:m_matrixWeightScalarKFP', [(0, (100, 100))])
        if style == 'ribbon':
            shapes.remove(shapes[-1])  # Replace the sprite renderer with a native trail.
            slot = 'ptxd_Trail:m_texInfoKFP'
            shapes.append(behaviour('Trail', slot, 37376,
                          dict(C4=0, C8=1, D4=0, D8=1, DC=.1, E0=.1, E4=0, EC='0x01000000')))
            curve(part, slot, [(0, (1, 1, 0, 0))])
            part.find('FxcFile').text = 'ptfx_trail'
            part.find('ShaderVars/Item/Unknown18').set('value', '3')
        part.find('FxcTechnique').text = dict(ribbon='RGBA', lit='RGBA_lit_soft',
                                             air='RGBA_soft', lens='RGB_refract')[style]
        # Distinct age curves for colour, opacity and width. A narrow, bright root
        # broadens briefly before thinning away behind a moving boot.
        anchored = style in ('lens', 'ribbon') or track == 1
        for side, factor in [('Min', 1 if anchored else .76), ('Max', 1)]:
            widths = [(t, (size*f*factor,)*2) for t, f in zip((0, .32, 1), scale)]
            curve(part, 'ptxu_Size:m_whd'+side+'KFP', widths)
            curve(part, 'ptxu_Colour:m_rgba'+side+'KFP', [
                (0, (*color, alpha*(1 if anchored else .44))),
                (.19, (*color, alpha)), (.64, (*(tint or color), alpha*.54)),
                (1, (*(tint or color), 0))])
        self.emitters.append(em)
        self.particles.append(part)

    def write(self):
        assert self.used == set(MAPS)
        OUT.mkdir(exist_ok=True, parents=True)
        for tex in MAPS:
            (OUT/('bw_'+tex+'.dds')).write_bytes(dds(tex))
        ET.indent(self.root)
        ET.ElementTree(self.root).write(OUT/'blackwhitefx.ypt.xml', encoding='utf-8', xml_declaration=True)
        print(len(self.effects), 'effects,', len(self.particles), 'layers,', len(self.used), 'textures')


def build(*, version=67):
    d = Dictionary()
    # The ASI moves the entire front and both lenses toward the live camera.
    d.add('ring', 'corona', life=.062, rate=52, size=2.48, alpha=.68, glow=.44,
          track=1, scale=(.96, 1, 1.05), style='air')
    d.add('fringe', 'corona', layer='ring', life=.082, rate=39, size=2.08, alpha=.36,
          track=1, scale=(.95, .98, 1.06), style='air', color=ICE)
    d.add('lens_fast', 'glass', life=.054, rate=55, size=4.4, alpha=.57,
          track=1, scale=(.87, 1, 1.08), style='lens')
    d.add('lens_slow', 'glass', life=.083, rate=40, size=3.54, alpha=.28,
          track=1, scale=(.88, 1, 1.12), style='lens')
    d.add('cloud', 'mist', life=.30, rate=34, size=.97, alpha=.19, spin=53,
          radius=.31, track=.99, noise=.073, scale=(.44, .98, 1.72), style='air')
    d.add('trail', 'ribbon', life=.192, rate=78, distance=.32, radius=.001, size=.17,
          alpha=.98, glow=.62, tint=ICE, scale=(.75, 1, .07), style='ribbon')
    d.add('filament', 'mist', layer='trail', life=.105, rate=61, distance=.12,
          spin=49, size=.123, alpha=.38, scale=(.66, 1.16, 1.32), style='air')
    # One-shot effects. Burst duration is independent of particle lifetime.
    d.add('dust', 'silt', burst=.18, life=1.28, rate=145, size=.88, alpha=.49,
          color=(.68, .59, .47), tint=(.81, .75, .68), spin=83, radius=.66,
          flat=True, speed=2.38, rise=.62, noise=.16, scale=(.31, 1.18, 2.45))
    d.add('dust_fine', 'mist', layer='dust', burst=.18, life=1.72, rate=69, size=1.03,
          alpha=.22, spin=47, color=(.75, .70, .62), speed=1.33, radius=.42, flat=True)
    d.add('debris', 'grit', burst=.125, life=.81, rate=314, size=.089, alpha=1,
          spin=399, color=EARTH, radius=.45, flat=True, speed=4.2, rise=1.45,
          gravity=-10.3, scale=(.86, 1, .71))
    if version >= 67:
        # Short jets at the moving tips of the ground cracks. Small dark
        # chunks land first. The lighter dust hangs above the open seam.
        d.add('crack', 'grit', burst=.086, life=.52, rate=192, size=.096, alpha=1,
              spin=405, color=(.21, .17, .14), tint=EARTH, radius=.103, flat=True,
              rise=1.08, speed=2.05, gravity=-9.81, scale=(.57, 1, .52))
        d.add('crack_silt', 'silt', layer='crack', burst=.086, life=.76, rate=103,
              size=.28, alpha=.62, color=(.52, .43, .32), tint=(.77, .70, .62),
              spin=71, radius=.14, flat=True, speed=1.12, rise=.31, noise=.082,
              scale=(.32, 1, 1.73))
    d.add('gust', 'silt', burst=.16, life=.78, rate=109, size=1.37, alpha=.35,
          spin=90, color=(.73, .69, .62), radius=.68, speed=3, flat=True, rise=.36)
    d.add('pressure', 'ripple', burst=.088, life=.43, rate=65, size=2, alpha=.32,
          scale=(.2, 1.38, 3.4), style='air')
    d.add('splash', 'spindrift', burst=.147, life=.72, rate=168, size=.72, alpha=.72,
          speed=4.9, gravity=-8.2, radius=.41, rise=1.25, flat=True, color=ICE, spin=114)
    d.add('wake', 'spindrift', life=.4, rate=58, distance=.15, size=.86, alpha=.52,
          speed=3.6, gravity=-6, radius=.39, rise=.81, flat=True, color=ICE, spin=81)
    if version >= 67:
        # A low, longer-lived foam layer beneath the wind spray. Use a
        # distance rate to avoid gaps on a long frame at high speeds.
        d.add('foam', 'mist', layer='wake', life=.69, rate=62, distance=.48,
              size=1.18, alpha=.69, color=(.82, .93, .97), tint=WHITE, radius=.47,
              rise=.14, speed=1.32, flat=True, spin=42, scale=(.44, 1.05, 1.44), style='air')
    d.add('flash', 'flare', burst=.09, life=.39, rate=81, size=1.47, alpha=.97,
          glow=2.4, tint=(1, .49, .1), scale=(.23, 1.26, 1.92), style='air')
    d.add('wind', 'mist', life=.56, rate=56, size=.48, alpha=.27, speed=7.8,
          radius=.185, rise=1.3, spin=106, noise=.12, style='air')
    d.add('frost', 'frost', life=.64, rate=89, size=.218, alpha=.89, speed=8.71,
          radius=.21, rise=1.46, spin=161, tint=(.29, .7, 1), glow=.48, style='air')
    d.add('heat', 'glass', life=.21, rate=43, size=.62, alpha=.46, speed=.42,
          spin=31, radius=.08, style='lens')
    d.add('steam', 'mist', burst=.115, life=.53, rate=108, size=.7, alpha=.31,
          radius=.16, spin=67, speed=1.5, rise=.92)
    d.add('sear', 'flare', burst=.13, life=.26, rate=141, size=.41, alpha=.92,
          color=(1, .56, .28), tint=(1, .21, .07), spin=89, radius=.1, speed=2,
          glow=1.2, style='air')
    return d


if __name__ == '__main__':
    build().write()
