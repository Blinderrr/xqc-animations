@echo off
cd /d "%~dp0"
if not exist delay.exe call build.cmd
if not exist delay.exe exit /b 1
delay.exe 1920 0 1344 1 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 30 -i - -i voice.m4a -vf "vflip,ass=subs.ass,format=yuv420p" -c:v h264_nvenc -preset p5 -rc vbr -cq 21 -b:v 0 -c:a copy -t 44.8 -movflags +faststart Fifteen_v2.mp4

