"""Package the playable profile without build inputs or alternate plugins."""
from pathlib import Path
import configparser
import hashlib
import re
import struct
import zipfile
import zlib

def require(test, message):
    if not test:
        raise ValueError(message)

asi=Path('dist/BlackWhite.asi').read_bytes()
pe=struct.unpack_from('<I',asi,60)[0]
require(asi[:2]==b'MZ' and asi[pe:pe+6]==b'PE\x00\x00\x64\x86','Expected a Windows AMD64 image')
require(b'ScriptHookV.dll' in asi and b'BlackWhite.ini' in asi,'Missing imports/profile')
config=configparser.ConfigParser(interpolation=None,inline_comment_prefixes=(';',))
config.read('BlackWhite.ini',encoding='utf-8')
require(len(config.sections())==43 and sum(len(config[s]) for s in config.sections())==734,'Unexpected profile')
anim=Path('anims/gtaxdev@flight.ycd').read_bytes()
data=zlib.decompress(anim[16:],-15)
clips={n.decode() for n in re.findall(rb'pack:/([a-z_]+)\.clip\x00',data)}
require(len(clips)==37,'Expected 37 clips')
for key in ('Hover','Fly','Supersonic'):
    require(config['Flight'][key+'Dict']=='gtaxdev@flight' and config['Flight'][key+'Anim'] in clips,key)
for key in ('Takeoff','Landing','SuperJump'):
    d,name,ms=config['Animations'][key].split('|')
    require(d=='gtaxdev@flight' and name in clips,key)
movement=Path('src/movement.hpp').read_text(encoding='utf-8')
used=set(re.findall(r'"([a-z_]+)"',movement))
used.update(config['Flight'][key+'Anim'] for key in ('Hover','Fly','Supersonic'))
used.update(config['Animations'][key].split('|')[1] for key in ('Takeoff','Landing','SuperJump'))
require(clips-used=={'impact'},'Unexpected legacy mapping: '+str(sorted(clips-used)))
v4=Path('anims/gtaxdev@flight_v4.ycd').read_bytes()
names={x.decode() for x in re.findall(rb'pack:/([A-Za-z_]+)\.clip\x00',zlib.decompress(v4[16:],-15))}
mapped=set(re.findall(r'"([A-Za-z_]+)"',Path('src/flight_v4.hpp').read_text(encoding='utf-8')))
require(len(names)==27 and names-mapped=={'Jump_Start','Jump_air','custom_anim','Levitate_Entrance'},'V4 mapping mismatch')
require('Landing_Fist' in names and b'Landing_Fist' in asi,'Missing Ctrl landing clip or binding')
water=configparser.ConfigParser(interpolation=None)
water.read('Superman.ini',encoding='utf-8')
require(water.sections()==['WaterWakeEffect','LandingImpact'] and len(water['WaterWakeEffect'])==12,
        'Missing WaterWakeEffect profile')
require(all(term in asi for term in (b'Superman.ini',b'WaterWakeEffect',b'water_boat_wash',
                                      b'water_boat_bow',b'BOAT_WATER_LOOP')), 'Missing boat wake bindings')
require(len(water['LandingImpact'])==11 and all(term in asi for term in
        (b'LandingImpact',b'ent_dst_concrete_large',b'LANDING_GEAR_HARD',b'SMALL_EXPLOSION_SHAKE')),
        'Missing LandingImpact profile or bindings')
files={'BlackWhite.asi':asi,'BlackWhite.ini':Path('BlackWhite.ini').read_bytes(),
       'Superman.ini':Path('Superman.ini').read_bytes()}
install=Path('GTA5')
install.mkdir(exist_ok=True)
for name,value in files.items():
    (install/name).write_bytes(value)
    require((install/name).read_bytes()==value,'Install file mismatch: '+name)
out=Path('dist/BlackWhite.zip')
with zipfile.ZipFile(out,'w') as archive:
    for name,value in files.items():
        archive.writestr(zipfile.ZipInfo(name),value,compress_type=zipfile.ZIP_DEFLATED,compresslevel=9)
with zipfile.ZipFile(out) as archive:
    require(archive.namelist()==list(files) and all(archive.read(k)==v for k,v in files.items()),'Archive mismatch')
print('SHA256',hashlib.sha256(asi).hexdigest(),'BlackWhite.asi')
print('SHA256',hashlib.sha256(out.read_bytes()).hexdigest(),out)
