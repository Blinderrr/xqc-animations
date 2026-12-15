@echo off
delay.exe 640 0 1006 35 | ffmpeg -y -loglevel error -f rawvideo -pix_fmt rgba -s 640x360 -i - -vf "vflip,scale=304:170,tile=5x6" -frames:v 1 -q:v 2 proof.jpg
