"""Package an already built BlackWhite DLL and the original project animations."""
import argparse
from pathlib import Path
import configparser
from zipfile import ZipFile, ZIP_DEFLATED
import struct
from flight_dictionary import clips

root=Path(__file__).resolve().parents[1]
def package(engine,output):
    data=engine.read_bytes()
    pe=struct.unpack_from('<I',data,60)[0]
    if data[:2]!=b'MZ' or data[pe:pe+6]!=b'PE\x00\x00\x64\x86' or b'BlackWhite' not in data:
        raise ValueError('Expected BlackWhite x64 from the Superman CMake target')
    ini=root/'Superman.ini'
    c=configparser.ConfigParser(interpolation=None)
    c.read(ini,encoding='utf8')
    if len(c.sections())!=31 or sum(map(len,c.values()))!=515:
        raise ValueError('Unexpected settings profile')
    if c['Overheat'].getint('LaserMaxMs') or c['Overheat'].getint('LaserCooldownMs'):
        raise ValueError('Unlimited beam defaults required')
    dictionary='gtaxdev@flight'
    asset=root/'anims'/(dictionary+'.ycd')
    names=clips(asset)
    if len(names)!=37 or any(name.encode()+b'\0' not in data for name in names):
        raise ValueError('Flight resource and compiled motions do not match')
    for mode in ('Hover','Fly','Supersonic'):
        if c['Flight'][mode+'Dict']!=dictionary or c['Flight'][mode+'Anim'] not in names:
            raise ValueError('Invalid flight binding: '+mode)
    for action in ('Takeoff','SuperJump','Landing'):
        d,name,_=c['Animations'][action].split('|')
        if d!=dictionary or name not in names:
            raise ValueError('Invalid action binding: '+action)
    output.parent.mkdir(exist_ok=True,parents=True)
    with ZipFile(output,'w',ZIP_DEFLATED) as z:
        z.writestr('GTA5/Superman.asi',data)
        z.write(ini,'GTA5/Superman.ini')
        z.write(root/'docs/FULL_RU.md','README_RU.md')
        z.write(asset,'anims/'+asset.name)
    with ZipFile(output) as z:
        if z.testzip() or z.read('GTA5/Superman.asi')!=data:raise ValueError('Archive verification failed')
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('engine',type=Path)
    parser.add_argument('output',type=Path)
    args=parser.parse_args()
    package(args.engine,args.output)
