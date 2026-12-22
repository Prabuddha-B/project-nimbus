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
    console.log('Standalone file passed');
    assert.deepEqual(errors,[]);
 }finally{
    console.log(await page.locator('#info').textContent());
    await page.screenshot({path:'build/last.png'});
    await browser.close();
 }
})().catch(e=>{console.error(e);process.exitCode=1});
