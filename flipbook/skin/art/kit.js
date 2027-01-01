// Flipbook's look, Carbon: near-black panels, synthwave pink for the main thing, blue for the second, six chop colours from ice blue to pink.
const BG='#111315',P1='#1D2023',P2='#24282C',LN='#30353A',EDGE='#454C52',INK='#EFF1EE',MUT='#A3ABA9',PINK='#FF5CAE',CY='#35B6FF',YEL='#86E4FF',DARK='#0A0B0C';
const CHOP=['#86E4FF','#35B6FF','#7A8DFF','#C07BFF','#FF5CAE','#FF9CCC'];
const F={h:s=>`700 ${s}px SG`,b:s=>`700 ${s}px Int`,s:s=>`600 ${s}px Int`,m:s=>`700 ${s}px JB`};
function T(c,t,x,y,font,col=INK,al='center',room=0,sp='0px'){let m=/(\d+)px/.exec(font),s=+m[1];c.letterSpacing=sp;c.font=font;while(room&&c.measureText(t).width>room){s--;c.font=font.replace(m[0],s+'px')}
 c.fillStyle=col;c.textAlign=al;c.textBaseline='middle';c.fillText(t,x,y);c.letterSpacing='0px'}
function box(c,x,y,w,h,r){c.beginPath();c.roundRect(x,y,w,h,r)}
function card(c,x,y,w,h,o={}){box(c,x+1,y+1,w-2,h-2,o.r??12);c.fillStyle=o.fill||P1;c.fill();c.lineWidth=o.width||2;c.strokeStyle=o.edge||LN;c.stroke()}
const cap=(c,t,x,y,col=MUT,al='left')=>T(c,t.toUpperCase(),x,y,F.s(19),col,al,0,'2px');
const alpha=(hex,a)=>hex+Math.round(a*255).toString(16).padStart(2,'0');
const tri=(c,x,y,r,dir)=>{c.save();c.translate(x,y);c.rotate({r:0,d:Math.PI/2,l:Math.PI,u:-Math.PI/2}[dir]);c.beginPath();c.moveTo(-r*.6,-r);c.lineTo(r,0);c.lineTo(-r*.6,r);c.closePath();c.fill();c.restore()};
// A slider: pink fill, white grip. mid = zero in the middle.
function bar(c,x,y,w,h,v,k,mid){box(c,x,y,w,h,h/2);c.fillStyle=BG;c.fill();c.lineWidth=2;c.strokeStyle=EDGE;c.stroke();const i=4,L=w-h,X=x+h/2+L*v,a=mid?Math.min(X,x+w/2):x+i,b=mid?Math.max(X,x+w/2):X;
 if(b-a>1){box(c,a,y+i,b-a,h-2*i,mid?3:(h-2*i)/2);c.fillStyle=k;c.fill()}if(mid){c.fillStyle=MUT;c.fillRect(x+w/2-1,y-5,2,h+10)}
 c.beginPath();c.arc(X,y+h/2,h/2+5,0,7);c.fillStyle='#fff';c.fill()}
