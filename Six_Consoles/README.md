# Six Consoles · Full Scale

33.53 秒，1920 × 1080，30 fps，1006 帧。画面由 C++17 与 GLSL 生成。Full Scale 版按估算的实际尺寸绘制道具，重新安排堆叠和镜头，并在结尾加入火箭落地与爆炸效果。

## 在 Windows 上重渲

准备 Visual Studio Build Tools（C++ 桌面开发工具和 Windows SDK）、OpenGL 3.3 兼容模式驱动、微软雅黑、Impact 和支持 libass 的 FFmpeg。把 FFmpeg 加入 PATH，并按本机安装位置调整 build.cmd 中的 vcvars64.bat 路径。

1. 在本目录运行 build.cmd。
2. 运行 silent.cmd，输出带字幕的 Six_FullScale_silent.mp4。
3. 如需有声版，在本目录放入与原时间轴匹配的 voice.m4a。运行 `python score.py` 生成 effects.wav、口型、事件和字幕，再运行 build.cmd 与 render.cmd，输出 Six_FullScale.mp4。有声渲染默认使用 NVENC。也可把 render.cmd 的 `-c:v h264_nvenc -preset p5 -rc vbr -cq 19 -b:v 0` 改为 `-c:v libx264 -preset fast -crf 18`。

## 场景与尺寸

- dimensions_cm.csv 记录道具外部尺寸的估算值，单位为厘米。dimensions.h 提供运行时数据。修改尺寸时同时更新两处，并检查 pile.h 中的摆放位置。
- 一个场景单位等于 10 厘米。桌面尺寸为 180 × 75 厘米，桌高 75 厘米。物件按外包尺寸缩放，再应用旋转。
- pile.h 编排物件的摆放和火箭落地轨迹。shots.h 定义分镜、取景和震动，shaders.h 处理画面与爆炸闪光。score.py 生成落地与爆炸音效。
