"""BlackWhite Legacy texture synthesis. Only numeric input, no resource reader."""
from functools import lru_cache
from math import atan2, cos, exp, floor, hypot, sin
from struct import pack

MAPS = dict(corona=256, mist=128, ribbon=128, silt=128, grit=128,
            ripple=256, glass=256, spindrift=128, flare=128, frost=128)


def unit(x):
    return min(1., max(x, 0.))


def smooth(x):
    x = unit(x)
    return x*x*(3-2*x)


@lru_cache(maxsize=65536)
def value(x, y):
    n = (x*328237 + y*8253729 + 3661) & 0xffffffff
    n = ((n ^ (n >> 13))*1274126177) & 0xffffffff
    return (n ^ (n >> 16))/4294967295


def noise(x, y):
    i, j = floor(x), floor(y)
    u, v = smooth(x-i), smooth(y-j)
    return ((value(i, j)*(1-u)+value(i+1, j)*u)*(1-v)
            + (value(i, j+1)*(1-u)+value(i+1, j+1)*u)*v)


def turbulence(x, y):
    return sum(k*noise(x*f+19, y*f-7) for f, k in
               [(3, .40), (7, .27), (15, .16), (31, .11), (63, .06)])


def bell(t):
    return exp(-t*t)


def sample(kind, x, y):
    """Coordinates are centred in a square. Return straight RGBA in [0,1]."""
    r, a = hypot(x, y), atan2(y, x)
    edge = smooth((.988-r)*7)
    if kind == 'glass':
        # Two opposite slopes in the wave front bend light in and out.
        t = r-.59-.011*sin(9*a+3*r)-.007*cos(17*a)
        d = .39*(bell((t+.068)/.075)-bell((t-.073)/.085))*edge
        return (.5+d*cos(a), .5+d*sin(a), 1-abs(d)*.45, edge*bell(t/.215))
    if kind == 'ribbon':
        # Tile along travel, fade across width. Keep a fine core at all LODs.
        u = 3.141592653589793*(x+1)
        w = y+.028*sin(2*u)
        gain = .78+.11*cos(3*u)+.09*sin(5*u+.7)
        alpha = (.58*bell(w/.17)+gain*.48*bell(w/.52)
                 + .12*bell((w-.35-.05*sin(3*u))/.083)
                 + .10*bell((w+.32+.04*cos(5*u))/.062))*smooth((1-abs(y))*5)
    elif kind == 'flare':
        alpha = bell(r/.24)+.34*bell(r/.53)+.6*bell(y/.019)*bell(x/.61)
    elif kind == 'ripple':
        alpha = .85*bell((r-.78)/.019)+.22*bell((r-.765)/.066)+.24*bell((r-.68)/.021)
    elif kind == 'frost':
        spoke = abs(sin(a*3+.4))
        alpha = .8*bell(r/.21)+bell(spoke*r/.032)*smooth((.88-r)*2)+.18*bell(r/.48)
    elif kind == 'grit':
        alpha = smooth((.53-r+.068*cos(5*a)-.09*sin(3*a)+.17*noise(x*6, y*8))*31)
        shade = .42+.36*noise(x*5, y*7)+.18*y
        return shade, shade, shade, alpha
    else:
        f = turbulence(x, y)
        if kind == 'corona':
            t = r-.711-.059*(f-.5)-.007*sin(11*a)
            rim = .81*bell(t/.029)+.29*bell((t+.014)/.085)
            lace = .41*bell((t+.102-.018*cos(7*a))/.018)
            fringe = (.32*bell((t-.078)/.081)+.11*bell((t+.17)/.13))
            alpha = (rim+lace)*(.43+f)+fringe*smooth((f-.25)*2.9)
        elif kind == 'mist':
            q = hypot(x+.11*sin(5*y), y+.06*cos(8*x))
            alpha = smooth((.83-q+(f-.5)*.81)*2.15)*(.23+.91*f)
        elif kind == 'silt':
            q = hypot(x*.95, y*1.12)
            alpha = smooth((.70-q+(f-.47)*1.12)*3)*(.26+.86*f)
            alpha += .22*smooth((noise(x*68, y*68)-.71)*6)
        elif kind == 'spindrift':
            alpha = smooth((f+.28*(1-r)-.48)*3.1)
            alpha += .71*smooth((noise(x*49, y*39)-.69)*5)
        else:
            raise ValueError(kind)
    return 1., 1., 1., unit(alpha if kind == 'ribbon' else alpha*edge)


def rgb565(pixel):
    red, green, blue = pixel[:3]
    return (round(red*31) << 11) | (round(green*63) << 5) | round(blue*31)


def block(pixels, colored):
    # BC3 with an independent 8-level alpha palette.
    alphas = [round(p[3]*255) for p in pixels]
    hi, lo = max(alphas), min(alphas)
    indices = 0
    if hi != lo:
        for i, a in enumerate(alphas):
            k = round(7*(hi-a)/(hi-lo))
            indices |= (0 if k == 0 else 1 if k == 7 else k+1) << (3*i)
    a8 = bytes([hi, lo])+indices.to_bytes(6, 'little')
    if not colored:
        return a8 + b'\xff\xff\x00\x00\x00\x00\x00\x00'
    # Resolve near-identical channel spans deterministically across libm
    # implementations before selecting the two endpoints of a normal block.
    pixels = [tuple(round(c*65536)/65536 for c in p[:3]) for p in pixels]
    axis = max(range(3), key=lambda k: max(p[k] for p in pixels)-min(p[k] for p in pixels))
    first = max(pixels, key=lambda p: p[axis])
    last = min(pixels, key=lambda p: p[axis])
    delta = first[axis]-last[axis]
    bits = 0
    if delta:
        for i, p in enumerate(pixels):
            k = round(3*(first[axis]-p[axis])/delta)
            bits |= (0, 2, 3, 1)[k] << (2*i)
    return a8+pack('<HHI', rgb565(first), rgb565(last), bits)


def dds(kind):
    n = MAPS[kind]
    levels = n.bit_length()-2  # Stop at the last complete 4 x 4 block.
    header = pack('<4s31I', b'DDS ', 124, 0xa1007, n, n, n*n, 0, levels,
                  *([0]*11), 32, 4, 0x35545844, *([0]*5), 0x401008, 0, 0, 0, 0)
    out = bytearray(header)
    grid = [[sample(kind, (2*x+1)/n-1, (2*y+1)/n-1) for x in range(n)] for y in range(n)]
    for level in range(levels):
        for y in range(0, n, 4):
            for x in range(0, n, 4):
                out.extend(block([p for row in grid[y:y+4] for p in row[x:x+4]],
                                 kind in ('glass', 'grit')))
        if n > 4:
            grid = [[tuple(sum(ch)*.25 for ch in zip(*grid[y][x:x+2], *grid[y+1][x:x+2]))
                     for x in range(0, n, 2)] for y in range(0, n, 2)]
            n //= 2
    assert len(out) == 128+sum((MAPS[kind] >> k)**2 for k in range(levels))
    return out
