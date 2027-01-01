// Draws the two pictures the MPC's own pages show: the Sounds mode tile and the Track Edit button.  node skin/art/tile.js
const {chromium}=require('playwright'),fs=require('fs'),path=require('path');
(async()=>{const b=await chromium.launch({args:['--allow-file-access-from-files']}),p=await b.newPage();await p.goto('file://'+path.join(__dirname,'art.html'));await p.evaluate(()=>names());
 const out=path.join(__dirname,'../../browser_images');
 for(const [n,w,h] of[['soundsmode',270,110],['trackedit',64,64]])fs.writeFileSync(path.join(out,n+'.png'),Buffer.from(await p.evaluate(([n,w,h])=>{const k=document.createElement('canvas');k.width=w;k.height=h;const c=k.getContext('2d');
  if(n=='trackedit'){c.beginPath();c.arc(32,32,31,0,7);c.clip();c.fillStyle=CHOP[1];c.fillRect(0,0,64,64);[0,2,1,3].forEach((v,i)=>{box(c,-1+i*17,0,15,64,2);c.fillStyle=CHOP[[0,4,1,5][i]];c.fill()});c.fillStyle='#fff';c.shadowColor='#000';c.shadowBlur=9;c.beginPath();c.moveTo(25,20);c.lineTo(45,32);c.lineTo(25,44);c.closePath();c.fill();c.fill()}
  else{box(c,0,0,w,h,12);c.fillStyle=BG;c.fill();const o=[0,3,1,4,2,0,5,1];o.forEach((v,i)=>{box(c,14+i*31,14,27,34,6);c.fillStyle=i==4?'#24282C':CHOP[v];c.fill()});T(c,'Flipbook',14,72,F.h(27),INK,'left');T(c,'2,100 CHOP RECIPES',15,96,F.b(12),CY,'left',0,'2px')}
  return k.toDataURL('image/png').split(',')[1]},[n,w,h]),'base64'));await b.close()})();
