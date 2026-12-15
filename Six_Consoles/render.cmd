@echo off
cd /d "%~dp0"
if not exist delay.exe call build.cmd
if not exist delay.exe exit /b 1
delay.exe 1920 0 1006 1 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgba -s 1920x1080 -framerate 30 -i - -i voice.m4a -i effects.wav -filter_complex "[0:v]vflip,ass=subs.ass,format=yuv420p[v];[1:a]aresample=48000[org];[org][2:a]amix=inputs=2:weights='1 0.65':normalize=0,alimiter=limit=0.96:latency=1[a]" -map "[v]" -map "[a]" -c:v h264_nvenc -preset p5 -rc vbr -cq 19 -b:v 0 -c:a aac -b:a 192k -t 33.534 -movflags +faststart Six_Consoles.mp4
