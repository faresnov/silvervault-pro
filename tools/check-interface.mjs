import {readFileSync,writeFileSync,mkdtempSync,rmSync} from 'node:fs';import {tmpdir} from 'node:os';import {join} from 'node:path';import {spawnSync} from 'node:child_process';
const html=readFileSync(new URL('../source/index.html',import.meta.url),'utf8');
const scripts=[...html.matchAll(/<script(?:\s[^>]*)?>([\s\S]*?)<\/script>/gi)].map(m=>m[1]).filter(s=>s.trim());
if(!scripts.length)throw Error('No inline JavaScript found');
const dir=mkdtempSync(join(tmpdir(),'vault-check-'));
try{for(const [i,code] of scripts.entries()){const path=join(dir,'script-'+i+'.js');writeFileSync(path,code);const result=spawnSync(process.execPath,['--check',path],{stdio:'inherit'});if(result.status!==0)throw Error('Syntax check failed')}}finally{rmSync(dir,{recursive:true,force:true})}
console.log('Embedded JavaScript syntax check passed');
