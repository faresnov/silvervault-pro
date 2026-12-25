from ctypes import *
import re
lib=CDLL('libLLVM.so.19.1')
p=c_void_p;s=c_char_p;i=c_int
def fn(name,t,*args):
 f=getattr(lib,'LLVM'+name);f.restype=t;f.argtypes=args;return f
for n in ('TargetInfo','Target','TargetMC','AsmParser','AsmPrinter'):fn('InitializeX86'+n,None)()
target=p()
err=s()
tr=b'x86_64-pc-windows-msvc'
assert not fn('GetTargetFromTriple',i,s,p,p)(tr,byref(target),byref(err))
tm=fn('CreateTargetMachine',p,p,s,s,s,i,i,i)(target,tr,b'generic',b'',2,0,0)
m=fn('ModuleCreateWithName',p,s)(b'vault')
fn('SetTarget',None,p,s)(m,tr)
src=open('vault.s').read()
src=re.sub(r'\s*\.section\s+\.rodata[^\n]*','\n.section .rdata,"dr"',src)
src=re.sub(r'^\s*\.(?:type|size|ident|file|section\s+\.note|hidden|local)[^\n]*','',src,flags=re.M)
src=re.sub(r'\.comm\s+(\S+?),(\d+),(\d+)',lambda m:'.comm '+m[1]+','+m[2]+','+str(int(m[3]).bit_length()-1),src)
src+='\n.section .rdata,"dr"\n.globl html\nhtml:\n.incbin "index.html"\n.byte 0\n'
src+=open("rsrc.s").read()
open('final.s','w').write(src)
a=src.encode()
fn('SetModuleInlineAsm2',None,p,s,c_size_t)(m,a,len(a))
assert not fn('TargetMachineEmitToFile',i,p,p,s,i,p)(tm,m,b'vault.obj',1,byref(err)),err.value
