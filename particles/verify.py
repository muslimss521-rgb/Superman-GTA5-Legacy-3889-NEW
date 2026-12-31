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
effects = {name(ptr(entries + i*8) + 0x20): ptr(entries + i*8) for i in range(count)}
names = effects.keys()
required = {'air_trail', 'sonic_boom', 'air_distortion', 'air_distortion_slower', 'water_turbulance', 'ground_break',
            'laserfxv2', 'laserfxv2_t', 'laserfxv2_50fps', 'laser_hit_haze', 'eyes_smoke',
            'solar_beam_inner', 'windfx', 'windfreezefx', 'shockwave', 'shockwave_sphere',
            'solar_exp', 'thunderclap_dust', 'water_rev', 'rock_explode'}
if required - names:
    raise ValueError(f'Missing BlackWhite effects: {sorted(required - names)}')
print(asset.name, count, 'effects', hashlib.sha256(raw).hexdigest())

emitter_dict = ptr(0x50)
emitters = ptr(emitter_dict + 0x30)
num = unpack_from('<H', data, emitter_dict + 0x38)[0]
by_name = {name(ptr(emitters + i*8) + 0x20): ptr(emitters + i*8) for i in range(num)}

# Follow the event the game actually uses, including its particle and shader.
event = ptr(ptr(effects['air_trail'] + 0x38))
trail = by_name['air_trail_line_e']
particle = ptr(event + 0x48)
if (ptr(event + 0x40) != trail or name(event + 0x38) != 'air_trail_line_p'
        or name(particle + 0x1b8) != 'ptfx_trail' or data[trail + 0x628]):
    raise ValueError('air_trail must use the continuous foot trail emitter and original trail shader')

# Legacy emitter properties in order: spawn over time, spawn over distance, lifetime.
def check_curve(label, index, expected):
    emitter = by_name[label]
    prop = ptr(ptr(emitter + 0x618) + 8*index)
    key = unpack_from('<I', data, prop + 0x68)[0]
    if key != (0x61c50318, 0xe00e5025, 0x9fc4652b)[index]:
        raise ValueError(f'Wrong {label} property {index}')
    if unpack_from('<HH', data, prop + 0x78) != (1, 1):
        raise ValueError(f'Expected one key for {label} property {index}')
    point = ptr(prop + 0x70)
    values = unpack_from('<ff', data, point + 16)
    if not all(abs(v - expected) < 1e-5 for v in values):
        raise ValueError(f'Unexpected {label} property {index}: {values}')


for label, rate, lifetime in [('air_trail_line_e', 60, .20),
                              ('sonic_boom_shock', 3, .35),
                              ('sonic_boom_shock_slow', 3, .35)]:
    check_curve(label, 0, rate)
    check_curve(label, 2, lifetime)
    print(label, rate, lifetime)
check_curve('air_trail_line_e', 1, .125)
print('air_trail distance rate 0.125')

# The two RGBA curves are properties of the particle, independent of the
# emitter rate and the per-source alpha multiplier controlled by the ASI.
behaviours = ptr(particle + 0x128)
num_behaviours = unpack_from('<H', data, particle + 0x130)[0]
blocks = [ptr(behaviours + 8*i) for i in range(num_behaviours)]
colour, = (b for b in blocks if unpack_from('<I', data, b + 8)[0] == 0x164aea72)
props = ptr(colour + 0x10)
curve = [(0., .18), (.2, .155), (.6, .025), (.8, 0.)]
for i, key in enumerate((0x7fae9df8, 0x60500691)):
    prop = ptr(props + i*8)
    if (unpack_from('<I', data, prop + 0x68)[0] != key or
            unpack_from('<HH', data, prop + 0x78) != (len(curve), len(curve))):
        raise ValueError('Missing air_trail colour curve')
    start = ptr(prop + 0x70)
    for j, (age, alpha) in enumerate(curve):
        inv = 1 / (age - curve[j-1][0]) if j else 0
        expected = (age, inv, 0., 0., 1., 1., 1., alpha)
        values = unpack_from('<8f', data, start + j*32)
        if not all(abs(v - e) < 1e-5 for v, e in zip(values, expected)):
            raise ValueError(f'Unexpected air_trail colour curve {i}, key {j}: {values}')
print('air_trail white, alpha', [alpha for _, alpha in curve])
