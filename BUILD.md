# Windows build

Use Visual Studio 2022 with Desktop development with C++, the v143 toolset and a Windows 10 or 11 SDK. Start with Win32. The project uses original GLUT and SOIL2.

## Dependencies

Set the environment variable `NimbusDepsRoot` before launching Visual Studio or pass it to MSBuild. By default it points to the ignored `_OpenGL` directory beside the project file. The Win32 layout is:

- `opengl/include/GL/glut.h`
- `opengl/lib/glut32.lib`
- `SOIL2/includes/SOIL2.h`
- `SOIL2/lib/soil2-debug.lib` for Debug (/MDd)
- `SOIL2/lib/soil2.lib` for Release (/MD)

Use matching library architecture and runtime. For x64, provide the same layout under `NimbusDepsRoot/x64` and a matching GLUT DLL. The bundled Win32 DLLs cannot be used with x64. The Windows SDK supplies the OpenGL and GLU import libraries.

From a VS 2022 Developer Command Prompt in the repository root, adjust the dependency path and run:

```bat
set "NimbusDepsRoot=D:\Libraries\_OpenGL"
msbuild Project_Nimbus.vcxproj /p:Configuration=Debug /p:Platform=Win32
```

Run with the project root as the working directory so relative texture paths resolve. Keep the correct GLUT runtime DLL beside the executable. For Release, supply the release SOIL2 library and switch the configuration to Release.

## Gameplay checks

The simulation runs at 60 ticks per second. A pause over 250 ms advances at most 15 ticks to avoid large jumps. The following checks need only the compiler and standard library. Keep assertions enabled.

```bat
cd tests
cl /nologo /EHsc /W4 GameplayTests.cpp ..\Game.cpp /Fe:checks.exe
checks.exe
```

The tests compare simulated frame rates, exercise an exact waypoint hit and check the pitch boundary, reset, catch threshold, victory freeze and long-frame limit.

## Portable Windows ZIP

Open an **x86 Native Tools Command Prompt for VS 2022** in the repository root. Use PowerShell 7 with the x86 compiler environment inherited from that prompt.

```bat
set "NimbusDepsRoot=D:\Libraries\_OpenGL"
pwsh -NoProfile -File .\Build-Portable.ps1
```

This packaging path builds optimized x86 code with the static C runtime (/MT). It compiles SOIL2 directly instead of using the Debug or Release libraries listed above. It needs these folders under the dependency root:

- `SOIL2/includes` with SOIL2.c, image_DXT.c, image_helper.c, wfETC.c and their headers
- `opengl/include/GL` with the original project GLUT headers
- `glut-3.7.6-bin` with the matching glut32.lib, glut32.dll and README-win32.txt

Use a fresh output directory on each run. The script refuses to overwrite a previous staging folder or ZIP. The output is `build/portable-x86/Project-Nimbus-Win32.zip`. Extract the entire folder and launch `Project_Nimbus.exe`. The bundled game uses the adjacent Textures folder, even when started from a different working directory. Windows supplies OpenGL and GLU.
