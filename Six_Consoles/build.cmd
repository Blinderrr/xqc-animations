@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Auxiliary\Build\vcvars64.bat" >nul
cl /nologo /O2 /fp:fast /EHsc /std:c++17 /W0 /wd4838 main.cpp user32.lib gdi32.lib opengl32.lib /Fe:delay.exe
