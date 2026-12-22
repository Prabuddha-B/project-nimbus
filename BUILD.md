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
