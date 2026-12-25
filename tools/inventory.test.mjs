import test from 'node:test';import assert from 'node:assert/strict';import {summarize} from './inventory.mjs';
const lot={id:'demo',label:'Fictional lot',grossOz:2,purity:.999,costUsd:40};
test('fine ounces and hypothetical valuation',()=>{const r=summarize([lot],25);assert.equal(r.fineOz,1.998);assert.ok(Math.abs(r.referenceValue-49.95)<1e-9);assert.ok(Math.abs(r.difference-9.95)<1e-9);});
test('unknown acquisition cost does not look like zero',()=>assert.equal(summarize([{...lot,costUsd:null}],25).difference,null));
test('rejects bad purity, duplicate lot and invalid prices',()=>{assert.throws(()=>summarize([{...lot,purity:1.2}],25));assert.throws(()=>summarize([lot,lot],25));assert.throws(()=>summarize([lot],NaN));});
