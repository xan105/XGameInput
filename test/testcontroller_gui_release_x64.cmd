@echo off
setlocal

REM Add the API DLL directory to the process's DLL search path
set "PATH=%~dp0..\build\XGameInput\output\x64\Release;%PATH%"

REM Launch the test executable.
start "" /D "%~dp0testcontroller" "%~dp0testcontroller\build\testcontroller_gui\output\x64\Release\testcontroller_gui.exe"

endlocal