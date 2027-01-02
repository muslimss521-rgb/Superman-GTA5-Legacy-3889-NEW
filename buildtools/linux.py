"""Cross-build with GCC 14 (Microsoft x64 ABI), LLVM 19 COFF and GNU ld."""
import ctypes as c
from pathlib import Path
import re, subprocess as sp, tempfile

def unwind(m):
    name, body = m.groups()
    lines = ['.seh_proc '+name,name+':']
    after,prologue = 2,True
    saves = [(r'pushq\s+%(\w+)',r'.seh_pushreg %\1'),
             (r'subq\s+\$(\d+), %rsp',r'.seh_stackalloc \1'),
             (r'movaps\s+%xmm([6-9]|1\d), (\d+)\(%rsp\)',r'.seh_savexmm %xmm\1, \2')]
    for line in body.splitlines():
        if re.match(r'^\s*(call|ret|j\w+|\.L)',line):
            prologue = False
        lines.append(line)
        if prologue:
            for pattern, directive in saves:
                match = re.fullmatch(pattern,line.strip())
                if match:
                    lines.append(match.expand(directive))
                    after = len(lines)
    lines.insert(after,'.seh_endprologue')
    return '\n'.join(lines+['.seh_endproc'])

def windows(text):
    text = text.replace('__isoc23_strtol','strtol')
    text = re.sub(r'(?m)^\s*\.(file|weak|local|section\s+\.note).*','',text)
    text = re.sub(r'\.section\s+\.(?:rodata|data\.rel\.ro).*','.section .rdata,"dr"',text)
    text = re.sub(r'\.section\s+\.text.*','.text',text)
    text = re.sub(r'\.type\s+(\S+), @function\n\1:\n(.*?)\s*\.size\s+\1,[^\n]*',unwind,text,flags=re.S)
    text = re.sub(r'(?m)^\s*\.(type|size).*','',text)
    libs = {
        'KERNEL32':'GetTickCount GetTickCount64 GetModuleFileNameA GetModuleHandleA GetProcAddress GetCurrentProcessId GetFullPathNameA GetPrivateProfileStringA GetPrivateProfileIntA',
        'USER32':'GetForegroundWindow GetAsyncKeyState GetWindowThreadProcessId',
        'WINMM':'mciSendStringA',
        'msvcrt':'memset memcpy strlen strcmp _stricmp sin acos cos pow sqrt asinf atan2f sqrtf tanf exp strstr strcspn atof atoi sprintf strchr strrchr strtol strtod fopen fread fclose fprintf',
        'ScriptHookV':'scriptWait'
    }
    for dll, names in libs.items():
        symbols = [s for s in names.split() if s+'@PLT' in text]
        if not symbols:
            continue
        text += f'\n.section .idata$2,"dw"\n.rva ilt{dll}\n.long 0,0\n.rva name{dll},iat{dll}\n'
        for index,prefix in [('4','ilt'),('5','iat')]:
            text += '.section .idata$'+index+',"dw"\n'+prefix+dll+':\n'
            for s in symbols:
                text += f'{prefix}{s}:\n.rva hint{s}\n.long 0\n'
            text += '.quad 0\n'
        text += f'.section .idata$6,"dw"\nname{dll}:\n.asciz "{dll}.dll"\n'
        for s in symbols:
            export = '?scriptWait@@YAXK@Z' if s=='scriptWait' else s
            text += f'.balign 2\nhint{s}:\n.short 0\n.asciz "{export}"\n'
            text = text.replace(s+'@PLT','*iat'+s+'(%rip)')
    if '@PLT' in text or '.init_array' in text:
        raise ValueError('Unresolved import or unexpected global constructor')
    return text.encode()

def assemble(data, obj):
    lib = c.CDLL('libLLVM-19.so')
    P,S,I = c.c_void_p,c.c_char_p,c.c_int
    def run(name,types=(),args=(),ret=None):
        fn = getattr(lib,'LLVM'+name)
        fn.argtypes = types
        fn.restype = ret
        return fn(*args)
    for part in ('TargetInfo','Target','TargetMC','AsmParser','AsmPrinter'):
        run('InitializeX86'+part)
    mod = run('ModuleCreateWithName',[S],[b'BlackWhite'],P)
    run('SetModuleInlineAsm2',[P,S,c.c_size_t],[mod,data,len(data)])
    target,err,triple = P(),S(),b'x86_64-pc-windows-msvc'
    if run('GetTargetFromTriple',[S,P,P],[triple,c.byref(target),c.byref(err)],I):
        raise RuntimeError(err.value)
    machine = run('CreateTargetMachine',[P,S,S,S,I,I,I],[target,triple,b'generic',b'',2,0,0],P)
    if run('TargetMachineEmitToFile',[P,P,S,I,P],[machine,mod,str(obj).encode(),1,c.byref(err)],I):
        raise RuntimeError(err.value)

with tempfile.TemporaryDirectory() as tmp:
    asm = Path(tmp)/'core.s'
    obj = Path(tmp)/'core.obj'
    flags = '''-S -std=c++17 -Wall -Wextra -Werror -Os -fno-stack-protector
    -fno-asynchronous-unwind-tables -fno-exceptions -fpie -mabi=ms -mno-red-zone
    -fno-ident -fno-optimize-sibling-calls -fno-strict-aliasing -fno-builtin
    -fno-jump-tables -maccumulate-outgoing-args -fno-reorder-blocks-and-partition
    -fno-shrink-wrap -fno-shrink-wrap-separate'''.split()
    sp.run(['g++',*flags,'src/BlackWhite.cpp','-o',asm],check=True)
    assemble(windows(asm.read_text()),obj)
    Path('dist').mkdir(exist_ok=True)
    sp.run(['ld','-mi386pep','--dll','--entry','DllMain','--no-insert-timestamp',
            '--exclude-all-symbols','-s','-o','dist/BlackWhite.asi',obj],check=True)
