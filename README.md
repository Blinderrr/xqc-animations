# Six Consoles & 15 分钟延迟

两部用 C++17 和 OpenGL 生成的短片。各目录可独立编译，镜头、动作和着色器都在源码中。

| 目录 | 片长 | 主要文件 |
| --- | --- | --- |
| [Six Consoles · Full Scale](Six_Consoles/) | 33.53 秒 | dimensions_cm.csv 记录道具尺寸，pile.h 和 shots.h 定义堆叠与镜头 |
| [15 分钟延迟](Fifteen_v2/) | 44.80 秒 | room.h、age.h 定义直播间及观众年龄变化 |

## 在 Windows 上预览

进入任一目录，按目录里的 README 配置 Visual Studio Build Tools 和 FFmpeg。运行 build.cmd 后执行 silent.cmd 即可生成 1080p、30 fps 的无声字幕版。口型数据已经预计算。

仓库不含视频、录音或编译产物。要用 render.cmd 输出有声版，请在对应目录准备与时间轴匹配的 voice.m4a。Six Consoles 还需先运行 python score.py 生成含火箭落地和爆炸声的 effects.wav，该脚本会同时重建字幕、事件和口型数据。
