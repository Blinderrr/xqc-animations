@echo off
cd /d "%~dp0"
if not exist delay.exe call build.cmd
if not exist delay.exe exit /b 1
delay.exe 1920 0 1006 1 | ffmpeg -y -f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 30 -i - -vf "vflip,ass=subs.ass,format=yuv420p" -c:v libx264 -preset fast -crf 18 -movflags +faststart Six_Consoles_silent.mp4
