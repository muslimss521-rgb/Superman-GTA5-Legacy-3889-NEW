"""Package an already built BlackWhite DLL and the original project animations."""
import argparse
from pathlib import Path
import configparser
from zipfile import ZipFile, ZIP_DEFLATED
import struct

root=Path(__file__).resolve().parents[1]
def package(engine,output):
    data=engine.read_bytes()
    pe=struct.unpack_from('<I',data,60)[0]
    if data[:2]!=b'MZ' or data[pe:pe+6]!=b'PE\x00\x00\x64\x86' or b'BlackWhite' not in data:
        raise ValueError('Expected BlackWhite x64 from the Superman CMake target')
    ini=root/'Superman.ini'
    c=configparser.ConfigParser(interpolation=None)
    c.read(ini,encoding='utf8')
    if len(c.sections())!=31 or sum(map(len,c.values()))!=513:
        raise ValueError('Unexpected settings profile')
    if c['Overheat'].getint('LaserMaxMs') or c['Overheat'].getint('LaserCooldownMs'):
        raise ValueError('Unlimited beam defaults required')
    assets=[]
    for mode in ('Hover','Fly','Supersonic'):
        dictionary=c['Flight'][mode+'Dict']
        asset=root/'anims'/(dictionary+'.ycd')
        if asset.parent!=root/'anims' or asset.read_bytes()[:4]!=b'RSC7':
            raise ValueError('Missing flight dictionary: '+dictionary)
        assets.append(asset)
    output.parent.mkdir(exist_ok=True,parents=True)
    with ZipFile(output,'w',ZIP_DEFLATED) as z:
        z.writestr('GTA5/Superman.asi',data)
        z.write(ini,'GTA5/Superman.ini')
        z.write(root/'docs/FULL_RU.md','README_RU.md')
        for asset in assets:z.write(asset,'anims/'+asset.name)
    with ZipFile(output) as z:
        if z.testzip() or z.read('GTA5/Superman.asi')!=data:raise ValueError('Archive verification failed')
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('engine',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    package(args.engine,args.output)
