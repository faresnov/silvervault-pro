export function summarize(lots,referencePrice){
 if(typeof referencePrice!=='number'||!Number.isFinite(referencePrice)||referencePrice<0)throw Error('Invalid reference price');
 const ids=new Set();let fineOz=0,totalCost=0,unknownCosts=0;
 for(const lot of lots){if(typeof lot.id!=='string'||!lot.id.trim()||ids.has(lot.id)||typeof lot.label!=='string'||!lot.label.trim()||!Number.isFinite(lot.grossOz)||lot.grossOz<=0||!Number.isFinite(lot.purity)||lot.purity<=0||lot.purity>1)throw Error('Invalid or duplicate lot');
  ids.add(lot.id);fineOz+=lot.grossOz*lot.purity;
  if(lot.costUsd===null||lot.costUsd===undefined)unknownCosts++;else{if(!Number.isFinite(lot.costUsd)||lot.costUsd<0)throw Error('Invalid lot cost');totalCost+=lot.costUsd;}
 }
 const value=fineOz*referencePrice;if(![fineOz,totalCost,value].every(Number.isFinite))throw Error('Numeric overflow');
 return {lotCount:lots.length,fineOz,referencePrice,referenceValue:value,knownCost:totalCost,unknownCosts,difference:unknownCosts?null:value-totalCost};
}
