@echo off
setlocal
set "NATIVE=%~dp0"
if "%NATIVE:~-1%"=="\" set "NATIVE=%NATIVE:~0,-1%"
for %%I in ("%NATIVE%\..") do set "ROOT=%%~fI"
set "OUT=%ROOT%\files"
set "OBJ=%NATIVE%\obj"
set "SDK_INC=C:\Users\shiyu\Documents\Project\shiyu\mod-sdk\Mod-SDK\runtime\native"

if not exist "%OUT%" mkdir "%OUT%"
if not exist "%OBJ%" mkdir "%OBJ%"

call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86
if errorlevel 1 exit /b 1

echo [Build] Compiling iphlpapi_proxy.cpp and l4d2_runtime.cpp (MSVC x86 /MT /O2 /MP)...
cl.exe /nologo /c /MT /O2 /MP /W4 /EHsc /utf-8 /DUNICODE /D_UNICODE /D_CRT_SECURE_NO_WARNINGS ^
  /I"%SDK_INC%" /I"%NATIVE%" /Fo"%OBJ%\\" ^
  "%NATIVE%\iphlpapi_proxy.cpp" "%NATIVE%\l4d2_runtime.cpp"
if errorlevel 1 exit /b 1

echo [Link] Linking files\iphlpapi.dll...
link.exe /nologo /DLL /MACHINE:X86 /OPT:REF /OPT:ICF /INCREMENTAL:NO ^
  /DEF:"%NATIVE%\iphlpapi.def" ^
  /OUT:"%OUT%\iphlpapi.dll" ^
  /IMPLIB:"%OBJ%\iphlpapi.lib" ^
  "%OBJ%\iphlpapi_proxy.obj" kernel32.lib user32.lib
if errorlevel 1 exit /b 1

echo [Link] Linking files\gamehub_l4d2_runtime.dll...
link.exe /nologo /DLL /MACHINE:X86 /OPT:REF /OPT:ICF /INCREMENTAL:NO ^
  /DEF:"%NATIVE%\gamehub_l4d2_runtime.def" ^
  /OUT:"%OUT%\gamehub_l4d2_runtime.dll" ^
  /IMPLIB:"%OBJ%\gamehub_l4d2_runtime.lib" ^
  "%OBJ%\l4d2_runtime.obj" kernel32.lib user32.lib
if errorlevel 1 exit /b 1

echo [Build] Success!
endlocal
