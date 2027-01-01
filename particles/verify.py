"""Independently read back the Legacy resource, event links and embedded DDS bytes."""
from pathlib import Path
from struct import unpack_from
import hashlib
import re
import sys
import zlib

from generate import build
from maps import dds

asset = Path(sys.argv[1]) if len(sys.argv) > 1 else Path(__file__).with_name('blackwhitefx.ypt')
raw = asset.read_bytes()
if raw[:4] != b'RSC7' or unpack_from('<I', raw, 4)[0] != 68:
    raise ValueError('Expected a Legacy YPT resource')
data = zlib.decompress(raw[16:], -15)
# Check the currently bundled BW60 pack and compile its BW67 successor.
source = build(version=67 if len(sys.argv) > 1 else 60)


def ptr(offset):
    address = unpack_from('<Q', data, offset)[0] - 0x50000000
    if not 0 <= address < len(data):
        raise ValueError(f'Bad resource pointer at {offset:#x}')
    return address


def name(offset):
    start = ptr(offset)
    return data[start:data.index(b'\0', start)].decode('ascii')


def count(offset):
    return unpack_from('<H', data, offset)[0]


def check(value, label):
    if not value:
        raise ValueError(f'Failed to verify {label}')


def game_name_id(label):
    # The unsigned JOAAT keys used to look up rules by name in a GTA dictionary.
    n = 0
    for c in label.lower().encode('ascii'):
        n = (n+c)*1025 & 0xffffffff
        n ^= n >> 6
    n = n*9 & 0xffffffff
    return (n ^ (n >> 11))*32769 & 0xffffffff


def table(offset, key, spec):
    dictionary = ptr(offset)
    entries = ptr(dictionary+0x30)
    total = count(dictionary+0x38)
    rows = [ptr(entries+8*i) for i in range(total)]
    check(count(dictionary+0x28) == total, 'dictionary key count')
    keys = unpack_from('<'+'I'*total, data, ptr(dictionary+0x20))
    check(list(keys) == sorted(set(keys)), 'sorted unique game name IDs')
    mapping = {name(row+key): row for row in rows}
    check(tuple(map(game_name_id, mapping)) == keys, f'rule lookup at {offset:#x}')
    check(len(mapping) == total and set(mapping) == {e.findtext('Name') for e in spec},
          f'dictionary {offset:#x} ({sorted(mapping)})')
    return mapping


check(name(0x10) == asset.stem == 'blackwhitefx', 'dictionary name')
effects = table(0x48, 0x20, source.effects)
# The compiler job receives no ASI sources or packaged YPT. The Linux job
# checks the complete repository and enforces a 1:1 runtime contract.
if len(sys.argv) == 1:
    src = Path(__file__).resolve().parents[1]/'src'
    used = {s for p in src.rglob('*') if p.suffix in ('.hpp', '.cpp')
            for s in re.findall(r'"(bw_[a-z0-9_]+)"', p.read_text(encoding='utf-8'))}
    check(used == set(effects), f'C++ / YPT mismatch: {sorted(used ^ set(effects))}')
emitters = table(0x50, 0x20, source.emitters)
particles = table(0x38, 0x120, source.particles)
for rule in source.effects:
    label = rule.findtext('Name')
    fx = effects[label]
    events = ptr(fx+0x38)
    expected = rule.findall('EventEmitters/Item')
    check(count(fx+0x40) == len(expected), label+' event count')
    pairs = set()
    for i in range(len(expected)):
        event = ptr(events+i*8)
        pairs.add((ptr(event+0x40), ptr(event+0x48)))
    check(pairs == {(emitters[e.findtext('EmitterRule')], particles[e.findtext('ParticleRule')])
                    for e in expected}, label+' emitter / particle links')

for pr in source.particles:
    label = pr.findtext('Name')
    part = particles[label]
    check(name(part+0x1b8) == pr.findtext('FxcFile')
          and name(part+0x1c0) == pr.findtext('FxcTechnique'), label+' shader')
    texture = ptr(ptr(part+0x1f0))
    check(name(texture+0x30) == pr.findtext('ShaderVars/Item/TextureName')
          and ptr(texture+0x28) > 0, label+' texture link')
    check(count(part+0x130) == len(pr.find('Behaviours')), label+' behaviours')

for label, emitter in emitters.items():
    expected = next(e for e in source.emitters if e.findtext('Name') == label)
    for i, prop in enumerate(expected.find('KeyframeProperties')):
        actual = ptr(ptr(emitter+0x618)+8*i)
        frames = prop.findall('Keyframes/Item')
        check(count(actual+0x78) == len(frames), f'{label} curve {i}')
        for j, frame in enumerate(frames):
            values = unpack_from('<ff', data, ptr(actual+0x70)+j*32+16)
            want = [float(frame.find(c+'ChannelColour').get('value')) for c in ('Red', 'Green')]
            check(all(abs(x-y) < 1e-4 for x, y in zip(values, want)), f'{label} curve {i} key {j}')

for tex in sorted(source.used):
    check(dds(tex)[128:] in data, 'embedded BC3 mip chain bw_'+tex)
print(asset.name, len(effects), 'effects,', len(emitters), 'emitters,', len(particles), 'particles,',
      len(source.used), 'generated DDS maps, SHA256', hashlib.sha256(raw).hexdigest())
