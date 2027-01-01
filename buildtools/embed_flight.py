"""Embed the four original BC3 masks from blackwhitefx.ypt. Compile HLSL offline."""
from pathlib import Path
import os
import subprocess
import sys
import zlib

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT/'particles'))
from maps import dds, MAPS


def emit(f, name, data):
    f.write(f'constexpr unsigned char {name}[]={{\n')
    for off in range(0, len(data), 32):
        f.write(','.join(str(x) for x in data[off:off+32])+',\n')
    f.write('};\n')


def masks(f):
    rsc = (ROOT/'particles/blackwhitefx.ypt').read_bytes()
    if rsc[:8] != b'RSC7D\0\0\0':
        raise ValueError('Expected a Legacy v68 YPT')
    raw = zlib.decompress(rsc[16:], -15)
    for name in ('ribbon', 'corona', 'glass', 'mist'):
        n = MAPS[name]
        # Locate by the complete mip chain. A stale .ypt or changed generator
        # fails the build instead of silently embedding a different image.
        pattern = dds(name)[128:]
        if raw.count(pattern) != 1:
            raise ValueError('Missing or duplicated BC3 data for '+name)
        offset = raw.index(pattern)
        emit(f, name, raw[offset:offset+n*n])
        f.write(f'constexpr unsigned {name}Size={n};\n')


def main():
    out = Path(sys.argv[1])
    with out.with_suffix('.tmp').open('w', encoding='ascii') as f:
        masks(f)
        sdk = Path(os.environ['ProgramFiles(x86)'])/'Windows Kits/10/bin'
        compiler = max(sdk.glob('10.*/x64/fxc.exe'),
                       key=lambda p: tuple(map(int, p.parent.parent.name.split('.'))))
        for name, entry in (('vs', 'VSMain'), ('ps', 'PSMain'),
                            ('groundVS', 'VSCrack'), ('groundPS', 'PSCrack')):
            kind = entry[:2].lower()
            dest = out.with_suffix('.'+name)
            subprocess.run([compiler, '/nologo', '/Ges', '/O3', '/T', kind+'_4_0',
                            '/E', entry, '/Fo', dest,
                            ROOT/'src/effects/flight.hlsl'], check=True)
            blob = dest.read_bytes()
            if blob[:4] != b'DXBC':
                raise ValueError('Invalid shader bytecode')
            emit(f, name, blob)
    out.with_suffix('.tmp').replace(out)


if __name__ == '__main__':
    main()
