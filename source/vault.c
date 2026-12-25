// Silver Vault Pro x64 desktop host. All OS calls use the Microsoft x64 ABI.
typedef unsigned long long U;
typedef unsigned int D;
typedef unsigned short W;
typedef void* P;
typedef struct {W family,port;D ip;U pad;} Address;
extern void ExitProcess(D);
extern int MessageBoxW(P,W*,W*,D);
extern D GetEnvironmentVariableW(W*,W*,D),GetFileAttributesW(W*),GetLastError(void),GetFileSize(P,P);
extern int CreateDirectoryW(W*,P),CloseHandle(P),ReadFile(P,P,D,D*,P),WriteFile(P,P,D,D*,P),FlushFileBuffers(P),MoveFileExW(W*,W*,D),CopyFileW(W*,W*,int),CreateProcessW(W*,W*,P,P,int,D,P,W*,P,P);
extern P CreateFileW(W*,D,D,P,D,D,P),CreateMutexW(P,int,W*),CreateThread(P,U,D(*)(P),P,D,P);
extern D GetTickCount(void);
extern int BCryptGenRandom(P,P,D,D);
extern int WSAStartup(W,P),bind(U,P,int),listen(U,int),getsockname(U,P,int*),recv(U,P,int,int),send(U,P,int,int),closesocket(U),setsockopt(U,int,int,P,int),select(int,P,P,P,P);
extern U socket(int,int,int),accept(U,P,P);
extern P WinHttpOpen(W*,D,W*,W*,D),WinHttpConnect(P,W*,W,D),WinHttpOpenRequest(P,W*,W*,W*,W*,P,D);
extern int WinHttpSetTimeouts(P,int,int,int,int),WinHttpSendRequest(P,W*,D,P,D,D,U),WinHttpReceiveResponse(P,P),WinHttpReadData(P,P,D,D*),WinHttpCloseHandle(P),WinHttpQueryHeaders(P,D,W*,P,D*,P);
extern char html[];
static W folder[1024],file[1100],bak[1100],tmp[1100],exe[1100],cmd[4096];
static char token[33],address[128],wsa[1024];
static volatile D last,closing;
#define LIMIT (12*1024*1024)
static char storage[LIMIT+1];
static void fail(W*t){MessageBoxW(0,t,L"Silver Vault Pro",16);ExitProcess(1);}
static int len(char*s){int n=0;while(s[n])n++;return n;}
static void add(char*s,char*t){s+=len(s);while((*s++=*t++));}
static void wa(W*s,W*t){while(*s)s++;while((*s++=*t++));}
static void path(W*s,W*t){wa(s,folder);wa(s,t);}
static void decimal(char*s,D n){if(n>=10)decimal(s,n/10);char a[2]={48+n%10,0};add(s,a);}
static int starts(char*s,char*t){while(*t)if(*s++!=*t++)return 0;return 1;}
static int writeAll(U fd,char*s,int size){while(size>0){int n=send(fd,s,size,0);if(n<=0)return 0;s+=n;size-=n;}return 1;}
static void respond(U fd,char*s,int size,char*type){
 char h[512];h[0]=0;add(h,"HTTP/1.1 200 OK\r\nContent-Type: ");add(h,type);add(h,"\r\nCache-Control: no-store\r\nX-Content-Type-Options: nosniff\r\nReferrer-Policy: no-referrer\r\nX-Frame-Options: DENY\r\nConnection: close\r\nContent-Length: ");decimal(h,size);add(h,"\r\n\r\n");if(writeAll(fd,h,len(h)))writeAll(fd,s,size);
}
static void json(U fd,char*s){respond(fd,s,len(s),"application/json");}
static void data(U fd){
 P f=CreateFileW(file,0x80000000,1,0,3,128,0);
 if(f==(P)-1){if(GetLastError()==2)json(fd,"null");return;}
 D n=GetFileSize(f,0),r=0;
 if(n>1&&n<=LIMIT&&ReadFile(f,storage,n,&r,0)&&n==r)respond(fd,storage,n,"application/json");
 CloseHandle(f);
}
static int store(D n){
 if(!starts(storage,"{\"version\":1,")||storage[n-1]!='}')return 0;
 P f=CreateFileW(tmp,0x40000000,0,0,2,128,0);if(f==(P)-1)return 0;
 D w=0;int ok=WriteFile(f,storage,n,&w,0)&&w==n&&FlushFileBuffers(f);CloseHandle(f);
 if(!ok)return 0;
 if(GetFileAttributesW(file)!=0xffffffff&&!CopyFileW(file,bak,0))return 0;
 return MoveFileExW(tmp,file,9);
}
static D feed(P arg){
 U fd=(U)arg>>4;int i=(U)arg&15;
 W*urls[]={L"/price/XAG",L"/price/XAU",L"/v8/finance/chart/SI%3DF?interval=1d&range=max",L"/v8/finance/chart/GC%3DF?interval=1d&range=max",L"/v8/finance/chart/%5ESP500TR?interval=1d&range=max",L"/graph/fredgraph.csv?id=FEDFUNDS",L"/graph/fredgraph.csv?id=DFII10",L"/graph/fredgraph.csv?id=CPIAUCSL",L"/dbXRates/USD"};
 P a=WinHttpOpen(L"Mozilla/5.0 SilverVaultPro/1.4",4,0,0,0),b=0,c=0;
 if(a){WinHttpSetTimeouts(a,5000,5000,8000,9000);b=WinHttpConnect(a,i>=9?L"query2.finance.yahoo.com":i==8?L"data-asg.goldprice.org":i<2?L"api.gold-api.com":i<5?L"query1.finance.yahoo.com":L"fred.stlouisfed.org",443,0);}
 if(b)c=WinHttpOpenRequest(b,L"GET",urls[i>=9?i-7:i],0,0,0,0x800000);
 D status=0,size=4;
 if(c&&WinHttpSendRequest(c,0,0,0,0,0,0)&&WinHttpReceiveResponse(c,0)&&WinHttpQueryHeaders(c,0x20000013,0,&status,&size,0)&&status==200){
 char*h="HTTP/1.1 200 OK\r\nContent-Type: text/plain\r\nX-Content-Type-Options: nosniff\r\nCache-Control: no-store\r\nConnection: close\r\n\r\n";
 char buf[1536];D n=0,count=0;
 if(writeAll(fd,h,len(h)))while(WinHttpReadData(c,buf,sizeof buf,&n)&&n&&count<5000000){if(!writeAll(fd,buf,n))break;count+=n;}
 }else {D code=status?status:GetLastError();char msg[120];msg[0]=0;add(msg,"{\"errorCode\":");decimal(msg,code?code:1);add(msg,status?",\"http\":true}":"}");json(fd,msg);}
 if(c)WinHttpCloseHandle(c);if(b)WinHttpCloseHandle(b);if(a)WinHttpCloseHandle(a);closesocket(fd);return 0;
}
static char req[32769];
static int serve(U fd){
 int n=0,end=0;D ms=4000;setsockopt(fd,65535,0x1006,&ms,4);setsockopt(fd,65535,0x1005,&ms,4);
 while(n<32768&&!end){
 int j=n>3?n-3:0,r=recv(fd,req+n,32768-n,0);if(r<=0)return 0;n+=r;req[n]=0;
 for(;j<=n-4;j++)if(starts(req+j,"\r\n\r\n")){end=j+4;break;}
 }
 if(!end)return 0;
 char host[100];host[0]=0;add(host,"Host: ");add(host,address+7);add(host,"\r\n");
 int good=0;D size=0;
 for(int j=0;j<end;j++)if(req[j]=='\n'){
 char*p=req+j+1;if(starts(p,host))good=1;
 if(starts(p,"Content-Length: ")||starts(p,"content-length: ")){p+=16;while(*p>='0'&&*p<='9'){size=size*10+*p++-'0';if(size>LIMIT)return 0;}}
 }
 if(!good)return 0;
 if(starts(req,"GET / HTTP/")){respond(fd,html,len(html),"text/html; charset=utf-8");return 0;}
 int post=starts(req,"POST /");if(!post&&!starts(req,"GET /"))return 0;
 char*p=req+(post?6:5);if(!starts(p,token)||p[32]!='/')return 0;p+=33;
 last=GetTickCount();closing=0;
 if(!post&&starts(p,"feed")&&p[4]>='0'&&p[4]<='9'&&(p[5]==' '||(p[4]=='1'&&(p[5]=='0'||p[5]=='1')&&p[6]==' '))){
 P thread=CreateThread(0,0,feed,(P)((fd<<4)+(p[5]==' '?p[4]-'0':10+p[5]-'0')),0,0);
 if(thread){CloseHandle(thread);return 1;}
 }else if(!post&&starts(p,"state "))data(fd);
 else if(post&&starts(p,"state ")&&size>12){
 D got=n-end;if(got>size)return 0;
 for(D i=0;i<got;i++)storage[i]=req[i+end];
 while(got<size){int r=recv(fd,storage+got,size-got,0);if(r<=0)return 0;got+=r;}
 storage[size]=0;json(fd,store(size)?"true":"false");
 }else{if(post&&starts(p,"close "))closing=1;json(fd,"true");}
 return 0;
}
static void launch(){
 W*roots[]={L"ProgramFiles(x86)",L"ProgramFiles",L"LOCALAPPDATA"};
 int found=0;
 for(int i=0;i<3&&!found;i++){
 D n=GetEnvironmentVariableW(roots[i],exe,1000);if(!n||n>=1000)continue;
 wa(exe,L"\\Microsoft\\Edge\\Application\\msedge.exe");found=GetFileAttributesW(exe)!=0xffffffff;
 }
 if(!found)fail(L"Microsoft Edge is required. Please install or repair Edge.");
 wa(cmd,L"\"");wa(cmd,exe);wa(cmd,L"\" --no-first-run --no-default-browser-check --user-data-dir=\"");wa(cmd,folder);wa(cmd,L"\\Window\" --window-size=1280,910 --app=");
 char url[200];url[0]=0;add(url,address);add(url,"/#");add(url,token);
 W u[200];int i=0;for(;url[i];i++)u[i]=url[i];u[i]=0;wa(cmd,u);
 U si[13],pi[3];for(i=0;i<13;i++)si[i]=0;si[0]=104;
 if(!CreateProcessW(exe,cmd,0,0,0,0,0,folder,si,pi))fail(L"Windows could not open the Silver Vault Pro window in Edge.");
 CloseHandle((P)pi[0]);CloseHandle((P)pi[1]);
}
void entry(){
 P mutex=CreateMutexW(0,0,L"Local\\SilverVaultProDesktop11");
 if(!mutex||GetLastError()==183)fail(L"Silver Vault Pro is already running. If you just closed it, wait a few seconds and try again.");
 D n=GetEnvironmentVariableW(L"LOCALAPPDATA",folder,960);if(!n||n>=960)fail(L"Cannot locate your local application data.");
 wa(folder,L"\\SilverVaultPro");if(!CreateDirectoryW(folder,0)&&GetLastError()!=183)fail(L"Unable to create the SilverVaultPro data folder.");
 path(file,L"\\Vault.json");path(bak,L"\\Previous.json");path(tmp,L"\\Saving.tmp");
 unsigned char a[16];char*hex="0123456789abcdef";
 if(BCryptGenRandom(0,a,16,2))fail(L"Could not initialize the local session.");
 for(int i=0;i<16;i++){token[i*2]=hex[a[i]>>4];token[2*i+1]=hex[a[i]&15];}
 if(WSAStartup(514,wsa))fail(L"Windows networking could not start.");
 U srv=socket(2,1,6);Address addr={2,0,0x0100007f,0};int al=16;
 if(srv==(U)-1||bind(srv,&addr,16)||listen(srv,24)||getsockname(srv,&addr,&al))fail(L"Local app connection unavailable.");
 add(address,"http://127.0.0.1:");decimal(address,(addr.port>>8)|((addr.port&255)<<8));
 launch();last=GetTickCount();
 D prev=last;for(;;){D now=GetTickCount();if(now-prev>30000u&&!closing)last=now;prev=now;if(now-last>=(closing?3500u:240000u))break;
 U set[2]={1,srv};D t[2]={1,0};
 if(select(0,set,0,0,t)>0){U fd=accept(srv,0,0);if(fd!=(U)-1&&!serve(fd))closesocket(fd);}
 }
 closesocket(srv);ExitProcess(0);
}
