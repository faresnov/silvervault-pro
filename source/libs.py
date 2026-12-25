import re,subprocess
names=re.findall(r'\b(\w+)\(', '\n'.join(x for x in open('vault.c') if x.startswith('extern ')))
names.remove('D')
for dll,group in [('user32',['MessageBoxW']),('bcrypt',['BCryptGenRandom']),('winhttp',[n for n in names if n.startswith('WinHttp')]),('ws2_32',[n for n in names if n[0].islower() or n=='WSAStartup']),('kernel32',names)]:
 open(dll+'.def','w').write('LIBRARY '+dll+'.dll\nEXPORTS\n'+'\n'.join(group)+'\n')
 for n in list(group):names.remove(n)
 subprocess.run(['ld','-mi386pep','--out-implib','lib'+dll+'.a','-shared',dll+'.def','-o','temp.dll'],stderr=subprocess.DEVNULL)
