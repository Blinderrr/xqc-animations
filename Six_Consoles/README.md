# SIX CONSOLES｜设备雪崩

33.53 秒，1920 × 1080，30 fps，1006 帧。原声来自用户提供的视频，画面均由 C++17 与 GLSL 计算生成。没有 Blender 工程或外部模型。为喜剧效果加入合成落地声与火箭彩蛋。

## 在 Windows 重渲

解压到可写目录，准备 Visual Studio Build Tools（C++ 桌面开发工具和 Windows SDK）、OpenGL 3.3 兼容模式驱动、微软雅黑和 Impact 字体。将支持 libass、NVENC 的 FFmpeg 放入 PATH。本机使用 GeForce RTX 3070 Ti。其他机器可编辑 build.cmd 中的 vcvars64.bat 路径。没有 NVIDIA 编码器时可将 render.cmd 的 -c:v h264_nvenc -preset p5 -rc vbr -cq 19 -b:v 0 换成 -c:v libx264 -preset fast -crf 18。

1. 运行 build.cmd 编译。
2. 运行 render.cmd 输出 Six_Consoles.mp4，会覆盖同名文件。请先提供 voice.m4a 并执行 python score.py 生成音效。
3. 可选执行 check.cmd 生成不含字幕的关键帧拼图。单帧检查可在 cmd.exe 中执行以下命令。

    delay.exe 1280 498 499 1 | ffmpeg -y -f rawvideo -pix_fmt rgba -s 1280x720 -i - -vf vflip still.png

渲染参数依次为画宽（32 的倍数）、开始帧、结束帧（不含）和步长。输出为从下向上排列的 RGBA。调整 C++ 文件后重新编译。

## 改编说明

- score.py 的 events 定义开口时间、件数、间隔和文案。可用 Python 3 执行 python score.py，从 voice.m4a 与 header.txt 重建 events.h、subs.ass、effects.wav 和 mouth.txt，再编译。物件进入画面后约 0.45 秒触地。6 台显示器、6 台主机和 10 台电脑按原话计数。其余复数是动画编排。含混处按支架、音效垫及猫饭盆表现。
- gear.h 与 pets.h 生成 20 类道具。pile.h 用六列堆高、重力抛落、阻尼回弹和压缩模拟碰撞，按物品外包高度近似。修改件数时留意列分配和取景范围。特殊批次由事件序号指定。
- body.h 按原片手工设定骨架动作，face.h 结合声音强度和重音控制上下唇、眉眼及发丝。约 22.85 至 27.49 秒取下耳机。
- shots.h 设定视点、目标、视野与撞击震动。geometry.h 生成曲面和基础几何。main.cpp 负责 OpenGL 上下文、显存帧缓冲与读回。shaders.h 绘制色块、描边、放射线和网点。
- 若对外发布，先确认原声音频使用权限。

