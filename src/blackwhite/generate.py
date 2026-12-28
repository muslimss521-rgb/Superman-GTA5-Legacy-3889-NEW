"""Generate typed INI bindings and ScriptHookV native IDs from the project SDK."""
import configparser, re, json
from pathlib import Path
here=Path(__file__).resolve().parent
root=here.parents[1]
c=configparser.ConfigParser(interpolation=None)
c.optionxform=str
c.read(root/'Superman.ini',encoding='utf8')
def kind(v):
    if v in ('true','false'):return 'bool'
    if re.fullmatch(r'-?[0-9]+',v):return 'int'
    if re.fullmatch(r'-?[0-9]+\.[0-9]+',v):return 'float'
    return 'text'
defs=['// Generated from Superman.ini. Regenerate with generate.py.']
load=['static void settings(){']
for k in c.sections():
    laser=k.startswith('Laser') and k[-1].isdigit()
    var='beams['+str(int(k[-1])-1)+']' if laser else k
    if not laser or k=='Laser1':
        defs.append('struct '+k+'Options {')
        for key,v in c[k].items():
            typ='float' if key in ('ConvergeDistance','EmpRadius','MuzzleGlowScale') else kind(v)
            if typ=='text':
                size=2048 if len(v)>125 else 160
                defs.append('    char %s[%d];'%(key,size))
            else:defs.append('    %s %s;'%(typ,key))
        defs.append('};')
        defs.append('static '+k+'Options '+('beams[5]' if laser else k)+';')
    for key,v in c[k].items():
        load.append('    readOption(%s.%s,"%s","%s",%s);'%(var,key,k,key,json.dumps(v)))
(here/'settings.inc').write_text('\n'.join(defs+load+['}'])+'\n')
sdk=(root/'sdk/ScriptHookV/inc/natives.h').read_text(errors='ignore')
source=set(re.findall(r'\b[A-Z_][A-Z_0-9]+\b',(here/'blackwhite.cpp').read_text()))
found={}
for name,hashcode in re.findall(r'static \w+ (\w+)\([^\n]*?invoke<\w+>\((0x[0-9a-fA-F]+)',sdk):
    if name in source:found[name]=hashcode
found.update(SYNC_PROBE='0x377906D8A31E5586',BEAM_SHOT='0xE3A7742E0B7A2F8B',KEYBOARD_MODE='0xA571D46727E2B718')
(here/'ids.inc').write_text('// ScriptHookV native hashes\n'+''.join('constexpr U64 '+n+'='+h+'ULL;\n' for n,h in sorted(found.items())))

# Keep the C++ state durations synchronized with the original YCD resources.
import sys
sys.path.insert(0,str(root/'tools'))
from flight_dictionary import clips
table=clips(root/'anims/gtaxdev@flight.ycd')
lines=['// Generated from gtaxdev@flight.ycd. Durations in milliseconds.']
for name,(_,duration) in sorted(table.items()):
    if not re.fullmatch('[a-z_]+',name):raise ValueError(name)
    lines.append('constexpr Motion %s{"%s",%d};'%(name,name,duration))
(here/'motions.inc').write_text('\n'.join(lines)+'\n')
