const {chromium} = require('playwright-core');
const assert = require('node:assert/strict');
(async()=>{
 const browser=await chromium.launch({channel:'chrome',headless:true,args:['--enable-unsafe-swiftshader','--use-angle=swiftshader']});
 const page=await browser.newPage({viewport:{width:960,height:600}});
 const errors=[];
 page.on('pageerror',e=>errors.push(String(e)));
 page.on('console',m=>{if(m.type()==='error')console.error(m.text())});
 try{
    await page.goto('http://127.0.0.1:8090/');
    const scene=async name=>{
       await page.waitForFunction(expected=>document.body.dataset.status===expected||
            document.body.dataset.status==='error',name,{timeout:45000});
       assert.equal(await page.locator('body').getAttribute('data-status'),name);
       await page.locator('canvas').waitFor({state:'visible'});
       console.log('Game state:',name);
    };
    await scene('ready');
    // Sample after the game callback, before the browser composites the frame.
    // Compare a still view while animations run.
    const checkFrames=async label=>{
       const stats=await page.evaluate(async()=>{
          const canvas=document.querySelector('#pitch'),gl=canvas.getContext('webgl2');
          const w=canvas.width,h=canvas.height;
          const grab=()=>new Promise(resolve=>requestAnimationFrame(()=>{
             const pixels=new Uint8Array(w*h*4);
             gl.readPixels(0,0,w,h,gl.RGBA,gl.UNSIGNED_BYTE,pixels);
             resolve(pixels);
          }));
          let prev=await grab(),worst=0,distinct=new Set();
          for(let i=0;i<prev.length;i+=256)distinct.add(prev[i]);
          for(let frame=0;frame<5;frame++){
             const pixels=await grab();
             let changes=0;
             for(let i=0;i<prev.length;i+=4){
                if(Math.abs(prev[i]-pixels[i])+Math.abs(prev[i+1]-pixels[i+1])+Math.abs(prev[i+2]-pixels[i+2])>36)changes++;
             }
             worst=Math.max(worst,changes);
             prev=pixels;
          }
          return {worst,total:w*h,distinct:distinct.size,error:gl.getError()};
       });
       console.log('Stationary pixels',label,stats);
       assert.equal(stats.error,0);
       assert.ok(stats.distinct>20,'Expected a rendered image');
       // The cape, flags, Snitch and flying car can move while the camera is still.
       assert.ok(stats.worst/stats.total<0.015,'Large patches changed with a stationary camera');
    };
    await checkFrames('night');
    await page.keyboard.press('z');
    await checkFrames('day');
    await page.keyboard.press('z');
    await page.screenshot({path:'build/ready.png'});
    await page.keyboard.press('Enter');
    await scene('playing');
    await page.keyboard.press('2');
    await page.keyboard.down('ArrowUp');
    await page.waitForFunction(()=>document.querySelector('#view').textContent==='Chase');
    await page.keyboard.up('ArrowUp');
    await page.keyboard.press('z');
    await page.screenshot({path:'build/chase.png'});
    await page.keyboard.press('3');
    await page.waitForFunction(()=>document.querySelector('#view').textContent==='Overhead');
    await page.click('#pause');
    await scene('paused');
    await page.click('#go');
    await scene('playing');
    await page.keyboard.press('r');
    await scene('ready');
    const {pathToFileURL}=require('node:url');
    await page.goto(pathToFileURL('build/Nimbus-Offline.html').href);
    await scene('ready');
    await page.click('#go');
    await scene('playing');
    await page.keyboard.press('2');
    await page.waitForFunction(()=>document.querySelector('#view').textContent==='Chase');
    await checkFrames('offline chase');
    console.log('Standalone file passed');
    assert.deepEqual(errors,[]);
 }finally{
    console.log(await page.locator('#info').textContent());
    await page.screenshot({path:'build/last.png'});
    await browser.close();
 }
})().catch(e=>{console.error(e);process.exitCode=1});
