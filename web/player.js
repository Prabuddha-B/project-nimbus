'use strict';
const $=s=>document.querySelector(s);
const canvas=$('#pitch'), overlay=$('#overlay'), info=$('#info'), go=$('#go');
const gl=canvas.getContext('webgl2',{alpha:false,antialias:true});
const vs=`#version 300 es
layout(location=0) in vec3 position;
layout(location=1) in vec2 uv;
layout(location=2) in vec4 color;
layout(location=3) in vec4 normal;
layout(location=4) in uint bits;
uniform vec4 projection;
uniform vec4 lights[5];
out vec4 tint;
out vec2 texUV;
flat out uint flags;
out float fog;
void main(){
 gl_Position=vec4(position.xy*projection.xy,position.z*projection.z+projection.w,-position.z);
 flags=bits;
 texUV=uv;
 tint=color;
 if((bits&64u)!=0u){
    vec3 n=normalize(normal.xyz*2.-1.);
    vec3 eye=normalize(-position);
    vec3 diffuse=vec3(.42),shine=vec3(0.);
    for(int i=0;i<5;i++){
        if(lights[i].w==0.)continue;
        vec3 v=lights[i].xyz-position;
        float d=max(length(v),.0001);
        vec3 l=v/d;
        vec3 power=i==0?vec3(.9):vec3(1.,.8,.3)/(.5+.01*d+.001*d*d);
        float ndl=max(0.,dot(n,l));
        diffuse+=power*ndl;
        if(ndl>0. && normal.w>0.)shine+=power*normal.w*pow(max(0.,dot(n,normalize(l+eye))),50.);
    }
    tint.rgb=min(vec3(1.),color.rgb*diffuse+shine);
 }
 fog=(bits&128u)==0u?0.:clamp((-position.z-50.)/1950.,0.,1.);
}`;
const fs=`#version 300 es
precision highp float;
precision highp int;
uniform highp sampler2DArray atlas;
in vec4 tint;
in vec2 texUV;
flat in uint flags;
in float fog;
out vec4 fragment;
void main(){
 vec4 col=tint;
 uint layer=flags&63u;
 // Compute derivatives on every invocation, before per-material branches.
 vec2 dx=dFdx(texUV),dy=dFdy(texUV);
 if(layer!=0u){
    vec2 st=texUV;
    if((flags&512u)!=0u)st.x=clamp(st.x,.001,.999);
    if((flags&1024u)!=0u)st.y=clamp(st.y,.001,.999);
    vec4 image=textureGrad(atlas,vec3(st,float(layer-1u)),dx,dy);
    col=(flags&256u)!=0u?image:col*image;
 }
 fragment=vec4(mix(col.rgb,vec3(.05,.1,.15),fog),col.a);
}`;

async function renderer(){
 const program=gl.createProgram();
 for(const [type,source] of [[gl.VERTEX_SHADER,vs],[gl.FRAGMENT_SHADER,fs]]){
    const s=gl.createShader(type);gl.shaderSource(s,source);gl.compileShader(s);
    if(!gl.getShaderParameter(s,gl.COMPILE_STATUS))throw Error(gl.getShaderInfoLog(s));
    gl.attachShader(program,s);
 }
 gl.linkProgram(program);
 if(!gl.getProgramParameter(program,gl.LINK_STATUS))throw Error(gl.getProgramInfoLog(program));
 gl.useProgram(program);
 const projection=gl.getUniformLocation(program,'projection'),lights=gl.getUniformLocation(program,'lights[0]');
 gl.bindBuffer(gl.ARRAY_BUFFER,gl.createBuffer());
 gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER,gl.createBuffer());
 for(let i=0;i<5;i++)gl.enableVertexAttribArray(i);
 gl.vertexAttribPointer(0,3,gl.FLOAT,false,32,0);
 gl.vertexAttribPointer(1,2,gl.FLOAT,false,32,12);
 gl.vertexAttribPointer(2,4,gl.UNSIGNED_BYTE,true,32,20);
 gl.vertexAttribPointer(3,4,gl.UNSIGNED_BYTE,true,32,24);
 gl.vertexAttribIPointer(4,1,gl.UNSIGNED_INT,32,28);
 gl.enable(gl.DEPTH_TEST);
 gl.depthFunc(gl.LESS);
 gl.disable(gl.DITHER);
 gl.bindTexture(gl.TEXTURE_2D_ARRAY,gl.createTexture());
 const paths=window.bundledTextures || await fetch('textures.json').then(response=>{
    if(!response.ok)throw Error('Could not load the texture list.');
    return response.json();
 });
 // WebGL defaults to NEAREST_MIPMAP_LINEAR. Interpolate within each mip level too.
 gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MIN_FILTER,gl.LINEAR_MIPMAP_LINEAR);
 gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_MAG_FILTER,gl.LINEAR);
 gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_S,gl.REPEAT);
 gl.texParameteri(gl.TEXTURE_2D_ARRAY,gl.TEXTURE_WRAP_T,gl.REPEAT);
 gl.texStorage3D(gl.TEXTURE_2D_ARRAY,10,gl.RGBA8,512,512,paths.length);
 let count=0;
 await Promise.all(paths.map(async(path,i)=>{
    const image=new Image();image.src=path;
    try{await image.decode()}catch{throw Error('Texture unavailable: '+(i+1))}
    gl.texSubImage3D(gl.TEXTURE_2D_ARRAY,0,0,0,i,512,512,1,gl.RGBA,gl.UNSIGNED_BYTE,image);
    $('progress').value=++count;
    info.textContent='Loading textures · '+count+' / '+paths.length;
 }));
 gl.generateMipmap(gl.TEXTURE_2D_ARRAY);
 const aniso=gl.getExtension('EXT_texture_filter_anisotropic');
 if(aniso){
    const limit=gl.getParameter(aniso.MAX_TEXTURE_MAX_ANISOTROPY_EXT);
    gl.texParameterf(gl.TEXTURE_2D_ARRAY,aniso.TEXTURE_MAX_ANISOTROPY_EXT,Math.min(4,limit));
 }
 if(gl.getError()!==gl.NO_ERROR)throw Error('Unable to upload game textures.');
 return function draw(mod){
    const buffer=mod.HEAPU8.buffer;
    gl.viewport(0,0,canvas.width,canvas.height);
    gl.depthMask(true);gl.clearColor(.04,.09,.12,1);gl.clear(gl.COLOR_BUFFER_BIT|gl.DEPTH_BUFFER_BIT);
    gl.uniform4fv(projection,new Float32Array(buffer,mod._projection(),4));
    gl.uniform4fv(lights,new Float32Array(buffer,mod._lights(),20));
    gl.bufferData(gl.ARRAY_BUFFER,new Uint8Array(buffer,mod._verts(),mod._vertexBytes()),gl.DYNAMIC_DRAW);
    gl.bufferData(gl.ELEMENT_ARRAY_BUFFER,new Uint32Array(buffer,mod._indices(),mod._indexCount()),gl.DYNAMIC_DRAW);
    const runs=new Uint32Array(buffer,mod._batches(),mod._batchCount()*3);
    for(let i=0;i<runs.length;i+=3){
        const mode=runs[i+2];
        gl.depthMask(Boolean(mode&2));
        if(mode&12){gl.enable(gl.BLEND);gl.blendFunc(gl.SRC_ALPHA,mode&8?gl.ONE:gl.ONE_MINUS_SRC_ALPHA)}
        else gl.disable(gl.BLEND);
        gl.drawElements(mode&1?gl.LINES:gl.TRIANGLES,runs[i+1],gl.UNSIGNED_INT,runs[i]*4);
    }
 };
}
function failure(e){
 console.error(e);overlay.hidden=false;go.hidden=true;$('progress').hidden=true;
 $('#title').textContent='Unable to start';info.textContent=e.message||String(e);
 document.body.dataset.status='error';
}
async function run(){
 if(location.protocol==='file:'&&!window.bundledTextures)throw Error('Serve this folder over HTTP to load WebAssembly and textures.');
 if(!gl)throw Error('This game requires WebGL 2. Enable hardware acceleration and reload.');
 const [mod,draw]=await Promise.all([Nimbus(window.bundledWasm?{wasmBinary:window.bundledWasm}:{}),renderer()]);
 mod._startGame();
 const state=()=>mod._state(0);
 const release=()=>{for(let k=37;k<=40;k++)mod._key(k,0)};
 let paused=false,previous=0,screen='',alive=true;
 function hud(){
    const scene=paused?'paused':['ready','playing','victory'][state()];
    const camera=mod._state(1);
    $('#view').textContent=['','Free roam','Chase','Overhead'][camera];
    $('#camera').textContent='View '+camera;
    $('#night').textContent=mod._state(2)?'Day':'Night';
    if(scene===screen)return;
    document.body.dataset.status=screen=scene;
    $('#pause').disabled=state()!==1;
    $('#pause').textContent=paused?'Resume':'Pause';
    overlay.hidden=scene==='playing';go.hidden=false;$('progress').hidden=true;
    if(overlay.hidden)return;
    $('#tag').textContent=scene==='victory'?'150 points':'Project Nimbus';
    $('#title').textContent=scene==='victory'?'You caught the Snitch!':paused?'Paused':'Golden chase';
    info.textContent=scene==='ready'?'Catch the Golden Snitch. Steer with the arrow keys. Press 2 for the chase camera.':paused?'Press Escape or Enter to return to the match.':'Press Enter for another flight.';
    go.textContent=scene==='victory'?'Fly again':paused?'Resume':'Start match';
 }
 function pause(value){
    if(state()!==1)return;
    paused=value;release();previous=0;hud();
 }
 function press(k){
    if(k===27){pause(!paused);return}
    if(k===114){paused=false;release();previous=0}
    if(k===13){
        if(paused){pause(false);return}
        if(state()===2)mod._key(114,1);
        if(state()===0)previous=0;
    }
    if(!paused)mod._key(k,1);
    hud();
 }
 go.onclick=()=>press(13);
 $('#camera').disabled=$('#night').disabled=false;
 $('#camera').onclick=()=>press(49+mod._state(1)%3);
 $('#night').onclick=()=>press(122);
 $('#pause').onclick=()=>pause(!paused);
 $('#full').onclick=async()=>{
    try{if(document.fullscreenElement)await document.exitFullscreen();else await $('#game').requestFullscreen()}
    catch{$('#full').hidden=true}
 };
 document.onfullscreenchange=()=>$('#full').textContent=document.fullscreenElement?'Exit full screen':'Full screen';
 const keyCode=e=>({ArrowLeft:37,ArrowUp:38,ArrowRight:39,ArrowDown:40,Escape:27,Enter:13}[e.key]||
    (e.key.length===1&&/^[123wasdqeijkluoptgzxr]$/i.test(e.key)?e.key.toLowerCase().charCodeAt(0):0));
 addEventListener('keydown',e=>{
    if(e.ctrlKey||e.metaKey||e.altKey)return;
    const k=keyCode(e);if(!k)return;
    if(k===13&&e.target instanceof Element&&e.target.matches('button:focus-visible')&&e.target.getClientRects().length)return;
    e.preventDefault();
    if(!e.repeat||'wasdqeijklu'.includes(e.key.toLowerCase()))press(k);
 });
 addEventListener('keyup',e=>{const k=keyCode(e);if(k>=37&&k<=40)mod._key(k,0)});
 addEventListener('blur',()=>{release();pause(true)});
 document.onvisibilitychange=()=>{if(document.hidden)pause(true)};
 for(const btn of document.querySelectorAll('[data-key]')){
    btn.onpointerdown=e=>{e.preventDefault();btn.setPointerCapture(e.pointerId);press(+btn.dataset.key)};
    btn.onlostpointercapture=()=>mod._key(+btn.dataset.key,0);
 }
 canvas.onwebglcontextlost=()=>{alive=false;failure(Error('Graphics context lost. Reload the page to restart.'))};
 function tick(now){
    if(!alive)return;
    try{
        const factor=Math.min(devicePixelRatio||1,1600/innerWidth,1000/innerHeight);
        const w=Math.max(1,Math.round(innerWidth*factor)),h=Math.max(1,Math.round(innerHeight*factor));
        const resized=canvas.width!==w||canvas.height!==h;
        if(resized){canvas.width=w;canvas.height=h}
        if(!paused||resized){
            const stamp=Math.floor(now);
            mod._frame(!paused&&previous?Math.max(0,stamp-previous):0,w,h);
            previous=paused?0:stamp;
            draw(mod);
            if(!screen&&gl.getError()!==gl.NO_ERROR)throw Error('WebGL could not draw the opening scene.');
            hud();
        }
        requestAnimationFrame(tick);
    }catch(e){failure(e)}
 }
 requestAnimationFrame(tick);
}
run().catch(failure);
