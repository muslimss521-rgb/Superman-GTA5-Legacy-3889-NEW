"""Check the packed Legacy asset consumed by BlackWhite.asi."""
from pathlib import Path
from struct import unpack_from
import hashlib
import zlib

asset = Path(__file__).with_name('blackwhitefx.ypt')
raw = asset.read_bytes()
if raw[:4] != b'RSC7' or unpack_from('<I', raw, 4)[0] != 68:
    raise ValueError('Expected a Legacy YPT resource')
data = zlib.decompress(raw[16:], -15)


def ptr(offset):
    address = unpack_from('<Q', data, offset)[0] - 0x50000000
    if not 0 <= address < len(data):
        raise ValueError(f'Bad resource pointer at {offset:#x}')
    return address


def name(offset):
    start = ptr(offset)
    return data[start:data.index(b'\0', start)].decode('ascii')


if name(0x10) != asset.stem:
    raise ValueError('PTFX dictionary name must match the filename')
rules = ptr(0x48)
entries = ptr(rules + 0x30)
count = unpack_from('<H', data, rules + 0x38)[0]
names = {name(ptr(entries + i*8) + 0x20) for i in range(count)}
required = {'air_trail', 'sonic_boom', 'air_distortion', 'air_distortion_slower', 'water_turbulance', 'ground_break',
            'laserfxv2', 'laserfxv2_t', 'laserfxv2_50fps', 'laser_hit_haze', 'eyes_smoke',
            'solar_beam_inner', 'windfx', 'windfreezefx', 'shockwave', 'shockwave_sphere',
            'solar_exp', 'thunderclap_dust', 'water_rev', 'rock_explode'}
if required - names:
    raise ValueError(f'Missing BlackWhite effects: {sorted(required - names)}')
print(asset.name, count, 'effects', hashlib.sha256(raw).hexdigest())

# Legacy ptxEmitterRule stores the rate and particle lifetime as the
# first and third keyframe properties. Both ranges must be constant.
emitter_dict = ptr(0x50)
emitters = ptr(emitter_dict + 0x30)
num = unpack_from('<H', data, emitter_dict + 0x38)[0]
by_name = {name(ptr(emitters + i*8) + 0x20): ptr(emitters + i*8) for i in range(num)}
for label, rate, lifetime in [('air_trail_line_e', 90, .32),
                              ('sonic_boom_shock', 48, .48),
                              ('sonic_boom_shock_slow', 48, .48)]:
    for index, expected in [(0, rate), (2, lifetime)]:
        prop = by_name[label] + 0xe0 + index * 0x90
        values = unpack_from('<ff', data, ptr(prop + 8) + 16)
        if unpack_from('<H', data, prop + 16)[0] != 1 or not all(abs(v-expected) < 1e-5 for v in values):
            raise ValueError(f'Unexpected {label} property {index}: {values}')
    print(label, rate, lifetime)
