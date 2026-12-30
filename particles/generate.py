"""Generate two original DXT5 opacity maps and a single Legacy PTFX dictionary."""
from math import sin, cos, exp, hypot, atan2
from pathlib import Path
from struct import pack
import xml.etree.ElementTree as ET
from schema import build_xml

OUT = Path('dist/ptfx')
OUT.mkdir(parents=True, exist_ok=True)


def opacity(x, y, ring):
    r, a = hypot(x, y), atan2(y, x)
    w = sin(17*x + 3*sin(7*y)) * cos(13*y + sin(9*x))
    f = sin(31*x + 4*w) * sin(39*y + 2*cos(23*x))
    if ring:
        # Irregular compression and dispersed curls instead of a painted outline.
        d = r - .715 - .033*w - .022*sin(7*a + w) - .012*f
        lobe = .65 + .22*sin(9*a + 3*w) + .13*cos(17*a - 2*f)
        density = lobe*(.67*exp(-(d/.062)**2) + .33*exp(-((d+.041)/.134)**2))
        density *= .82 + .18*f
    else:
        d = max(0, r + .09*w + .045*f)
        density = exp(-3*d*d) * (.79 + .18*w + .12*f)
    return round(255 * min(1, density * max(0, min(1, (1-r)*7))))


def block(values):
    # BC3 with constant white RGB and a locally fitted eight-level alpha palette.
    hi, lo = max(values), min(values)
    palette = [hi, lo] + [((7-i)*hi+i*lo)//7 for i in range(1, 7)]
    bits = sum(min(range(8), key=lambda k: abs(palette[k]-v)) << (3*j)
               for j, v in enumerate(values))
    return bytes([hi, lo]) + bits.to_bytes(6, 'little') + pack('<HHI', 65535, 65534, 0)


def texture(name, n, ring):
    mips = n.bit_length()-2
    data = bytearray(pack('<4s31I', b'DDS ',124,0xa1007,n,n,n*n,0,mips,*([0]*11),
                          32,4,0x35545844,*([0]*5),0x401008,0,0,0,0))
    p = [[opacity((2*x+1)/n-1, (2*y+1)/n-1, ring) for x in range(n)] for y in range(n)]
    for _ in range(mips):
        for y in range(0,n,4):
            for x in range(0,n,4):
                data.extend(block([p[y+j][x+i] for j in range(4) for i in range(4)]))
        p = [[sum(p[j][i] for j in (y,y+1) for i in (x,x+1))//4
              for x in range(0,n,2)] for y in range(0,n,2)]
        n //= 2
    (OUT / (name+'.dds')).write_bytes(data)
    return mips


def rule(name, ring):
    size = 256 if ring else 128
    tex = name+'_map'
    mips = texture(tex, size, ring)
    xml = ET.fromstring(build_xml(name, tex, (.90,.96,1.0),
        lifetime=.048 if ring else .35, size=1 if ring else .65,
        rate=55 if ring else 350, speed=0 if ring else .24,
        radius=.001 if ring else .042, rise=0, alpha=.70 if ring else .75,
        spin=0 if ring else 32, tex_w=size, tex_h=size, tex_mips=mips))

    if ring:
        # The ASI drives expansion. Random sprite growth creates multiple ghost rings.
        for node in xml.iter():
            if node.findtext('Name') in ('ptxu_Size:m_whdMinKFP','ptxu_Size:m_whdMaxKFP'):
                for frame in node.findall('Keyframes/Item'):
                    for axis in ['RedChannelColour','GreenChannelColour']:
                        frame.find(axis).set('value', '1')
    return xml


root = rule('bw_condensation', False)
root.find('Name').text = 'blackwhite_fx'
for section in rule('bw_pressure', True):
    if section.tag.endswith('Dictionary'):
        root.find(section.tag).extend(section)
ET.ElementTree(root).write(OUT/'blackwhite_fx.ypt.xml', encoding='utf-8', xml_declaration=True)
