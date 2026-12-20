@echo off
rem Increased Stash Bag Size - builds bin\IncreasedStashBagSize.asi
setlocal EnableExtensions
cd /d "%~dp0"
if not defined NO_PAUSE (echo %CMDCMDLINE% | findstr /I /C:"/c " >nul && set "PAUSE_AT_END=1")

if not exist "src\IncreasedStashBagSize.cpp" goto no_src

rem ---- Visual Studio --------------------------------------------------------
where cl >nul 2>&1 && goto have_cl
set "VCVARS="
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" goto no_vs
setlocal EnableDelayedExpansion
for /f "usebackq delims=" %%I in (`""!VSWHERE!" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath"`) do if exist "%%I\VC\Auxiliary\Build\vcvars64.bat" set "VCVARS=%%I\VC\Auxiliary\Build\vcvars64.bat"
endlocal & set "VCVARS=%VCVARS%"
if not defined VCVARS goto no_vs
call "%VCVARS%" >nul
where cl >nul 2>&1 || goto no_vs
:have_cl

rem ---- ViceHook.lib from its export list -----------------------------------
if not exist build mkdir build
if not exist "build\ViceHook.lib" (
  lib /nologo /machine:x64 /def:"include\vicehook\ViceHook.def" /out:build\ViceHook.lib >nul
  if errorlevel 1 goto fail
)

rem ---- the plugin ----------------------------------------------------------
if not exist bin mkdir bin
echo Building IncreasedStashBagSize.asi ...
cl /nologo /std:c++17 /O2 /EHsc /MT /LD /utf-8 /W3 /D_CRT_SECURE_NO_WARNINGS ^
   /Iinclude ^
   /Fo:build\IncreasedStashBagSize.obj ^
   src\IncreasedStashBagSize.cpp ^
   /link /NOLOGO /LIBPATH:build ViceHook.lib kernel32.lib /OUT:bin\IncreasedStashBagSize.asi
if errorlevel 1 goto fail
del build\IncreasedStashBagSize.exp build\IncreasedStashBagSize.lib 2>nul
echo.
echo Built bin\IncreasedStashBagSize.asi
goto done

:no_src
echo src\IncreasedStashBagSize.cpp not found.
goto fail
:no_vs
echo Visual Studio's C++ compiler was not found (install "Desktop development with C++").
goto fail
:fail
set "FAILED=1"
echo Build stopped.
:done
if defined PAUSE_AT_END pause
if defined FAILED exit /b 1
exit /b 0
