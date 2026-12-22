$ErrorActionPreference='Stop'
$dep=$env:NimbusDepsRoot
if(!$dep){throw "Set NimbusDepsRoot to the directory containing SOIL2, opengl and glut-3.7.6-bin."}
$dep=(Resolve-Path -LiteralPath $dep).Path
$root=$PSScriptRoot
[xml]$proj=Get-Content -LiteralPath (Join-Path $root 'Project_Nimbus.vcxproj') -Raw
$cpp=@($proj.Project.ItemGroup.ClCompile.Include | Where-Object {$_} | ForEach-Object {Join-Path $root $_})
$soil=Join-Path $dep 'SOIL2\includes'
$glut=Join-Path $dep 'glut-3.7.6-bin'
$glHeaders=Join-Path $dep 'opengl\include\GL'
$dir=Join-Path $root 'build\portable-x86'
$stage=Join-Path $dir 'Project-Nimbus'
if((Test-Path $stage) -or (Test-Path "$dir\Project-Nimbus-Win32.zip")){throw "Use a fresh build directory to avoid including old files."}
New-Item -ItemType Directory -Path $stage -Force | Out-Null
Push-Location $dir
try {
    $common=@('/nologo','/O2','/MT','/DNDEBUG','/DWIN32','/D_CRT_SECURE_NO_WARNINGS',"/I$soil","/I$glHeaders")
    $c=@('SOIL2.c','image_DXT.c','image_helper.c','wfETC.c') | ForEach-Object {Join-Path $soil $_}
    & cl.exe @common /MP4 /TC /c $c
    if($LASTEXITCODE){throw 'SOIL2 compilation failed'}
    & lib.exe /nologo /out:soil2-static.lib SOIL2.obj image_DXT.obj image_helper.obj wfETC.obj
    if($LASTEXITCODE){throw 'SOIL2 archive failed'}
    & cl.exe @common /MP4 /EHsc /permissive- /W3 $cpp "/Fe:$stage\Project_Nimbus.exe" /link /MACHINE:X86 /INCREMENTAL:NO /OPT:REF /OPT:ICF "/LIBPATH:$glut" soil2-static.lib glut32.lib glu32.lib opengl32.lib user32.lib gdi32.lib
    if($LASTEXITCODE){throw 'Game build failed'}
    Copy-Item "$glut\glut32.dll","$glut\README-win32.txt" -Destination $stage
    Copy-Item "$root\Textures" -Recurse -Destination $stage
    Copy-Item "$root\PLAY.txt" -Destination $stage
    Compress-Archive -LiteralPath $stage -DestinationPath "$dir\Project-Nimbus-Win32.zip" -CompressionLevel Fastest
} finally {Pop-Location}
