"""Reassemble the gameplay region, verify the original PE and package the flight profile."""
from pathlib import Path
import configparser
import hashlib
import lzma
import os
import re
import subprocess
import tempfile
import zipfile
import zlib

os.chdir(Path(__file__).resolve().parent)
ASI = '0c8ffd1c4703fa40594573a1db23f7e38c28ae9382d760cee6812339ef5b4928'
INI = 'a71e37f5eb95eb8b16211cd27ba67cee79c6c725c49b11eb82fe7c45b7d69727'
YCD = '46db5cdb5da67bc5087b9728092ce7f1848b41442e6643f28c20bb5dc7374d13'
DICT = 'gtaxdev@flight'
BINDINGS = {
    'Flight': {'HoverDict': DICT, 'HoverAnim': 'hover',
               'FlyDict': DICT, 'FlyAnim': 'flight',
               'SupersonicDict': DICT, 'SupersonicAnim': 'superboost'},
    'Animations': {'SuperJump': DICT+'|launch|0', 'Takeoff': DICT+'|takeoff|0',
                   'Landing': DICT+'|land|0'}
}

def check(ok, detail):
    if not ok:
        raise ValueError(detail)

def digest(data):
    return hashlib.sha256(data).hexdigest()

def assemble():
    with tempfile.TemporaryDirectory() as tmp:
        obj = Path(tmp)/'game.o'
        raw = Path(tmp)/'game.bin'
        subprocess.run(['as','--64','src/game.s','-o',obj], check=True)
        subprocess.run(['objcopy','-O','binary','-j','.text',obj,raw], check=True)
        code = raw.read_bytes()
    # PE .text begins at file offset 0x600, RVA 0x1000.
    # layout.xz contains the prefix and suffix with this whole interval omitted.
    check(len(code)==0x28d00-0x1390, 'Unexpected game region length')
    rest = lzma.decompress(Path('src/layout.xz').read_bytes())
    image = rest[:0x990] + code + rest[0x990:]
    check(digest(image)==ASI, 'The image differs from the supplied Superman.asi')
    return image

def settings(ycd):
    check(digest(ycd)==YCD and ycd.startswith(b'RSC7'), 'Unexpected flight dictionary')
    names = set(re.findall(rb'pack:/([a-z_]+)\.clip\x00',zlib.decompress(ycd[16:],-15)))
    check(len(names)==37,'Clip count mismatch')
    source = Path('reference/Superman.ini').read_bytes()
    check(digest(source)==INI,'Unexpected reference INI')
    output = []
    section = ''
    for line in source.decode('utf-8').splitlines(keepends=True):
        if line.startswith('['):
            section = line.strip()[1:-1]
        key = line.split('=',1)[0].strip()
        if key in BINDINGS.get(section,{}):
            value = BINDINGS[section][key]
            if not key.endswith('Dict'):
                clip = value.split('|')[1] if '|' in value else value
                check(clip.encode() in names, 'Missing clip '+clip)
            line = re.sub(r'(=[ \t]*)[^;\r\n]+',lambda m:m[1]+value,line,count=1)
        output.append(line)
    profile = ''.join(output)
    def parse(text):
        c = configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(';',))
        c.optionxform = str
        c.read_string(text)
        return {(s,k):v for s in c.sections() for k,v in c[s].items()}
    old = parse(source.decode('utf-8'))
    new = parse(profile)
    expected = {(s,k):v for s,opts in BINDINGS.items() for k,v in opts.items()}
    check(len({s for s,k in old})==31 and new=={**old,**expected}, 'INI mismatch')
    check(sum(old[key]!=new[key] for key in old)==9, 'Expected exactly 9 field changes')
    print(len(old),'settings, 31 sections, 9 animation fields changed, 37 clips verified')
    return profile.encode('utf-8')

def main():
    image = assemble()
    path = Path('anims')/(DICT+'.ycd')
    ycd = path.read_bytes()
    ini = settings(ycd)
    files = {'GTA5/Superman.asi':image,'GTA5/Superman.ini':ini,
             path.as_posix():ycd,'README_RU.md':Path('README.md').read_bytes()}
    Path('dist').mkdir(exist_ok=True)
    Path('Superman.ini').write_bytes(ini)
    out = Path('dist/Superman.zip')
    with zipfile.ZipFile(out,'w') as archive:
        for name,data in files.items():
            entry = zipfile.ZipInfo(name)
            entry.create_system = 3
            archive.writestr(entry,data,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
    with zipfile.ZipFile(out) as archive:
        check(archive.namelist()==list(files) and all(archive.read(k)==v for k,v in files.items()),'ZIP integrity')
    print('Superman.asi SHA-256:',digest(image))
    print(out,digest(out.read_bytes()))

if __name__=='__main__':
    main()
