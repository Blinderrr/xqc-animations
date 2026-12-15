# 15 分钟延迟 · Fifteen

44.8 秒，1920 × 1080，30 fps，共 1344 帧。所有画面由 C++17 和 GLSL 生成。原声摘自用户提供的真人直播视频，未使用参考动画画面。开头和结尾的弹幕为喜剧改编。

## 在 Windows 上重渲

1. 解压到可写目录。使用 Visual Studio Build Tools 的 C++ 桌面工具、Windows SDK，另需支持 OpenGL 3.3 兼容模式的显卡驱动、微软雅黑字体和 PATH 中含 libass 和 h264_nvenc 的 FFmpeg。实测为 RTX 3070 Ti。若本机工具链目录不同，请改 build.cmd 的 vcvars64.bat 路径。
2. 运行 build.cmd 编译，准备好 voice.m4a 后再运行 render.cmd。若未编译，render.cmd 也会尝试编译。输出 Fifteen_v2.mp4，会覆盖同名文件。改动 C++ 或头文件后先重新编译。编码不支持 NVENC 时，可将 -c:v h264_nvenc -preset p5 -rc vbr -cq 21 -b:v 0 改为 -c:v libx264 -preset fast -crf 18。
3. 用 cmd.exe 而非旧版 PowerShell 传递原始像素。单独查看第 141 帧可执行以下命令。

    delay.exe 1280 141 142 1 | ffmpeg -y -f rawvideo -pix_fmt rgba -s 1280x720 -i - -vf vflip -frames:v 1 still.png

参数依次为画宽（选择 32 的倍数）、起始帧、结束帧（不含）、步长。高为宽的 9/16。输出为自下向上排列的 RGBA。只输出连续片段时，音频、字幕时间要相应调整。

## 怎么改

- shots.h 按秒选场、设定 eye 机位、target 目标和 focal 焦距系数。Y 向上，Z 正向朝镜头。机位可自由修改，布景按拍摄方向搭建，绕到背后可能看到布景边缘。
- geometry.h 生成网格和局部坐标变换。main.cpp 管理 Windows OpenGL 上下文、帧缓冲和读回。shaders.h 负责方向光阴影、屏幕空间遮蔽、景深、泛光和色调映射。
- face.h 用轮廓插值和曲面构造头部，score 按秒给出眼睑、眉毛倾角、左右偏移、嘴角、上唇、噘嘴、下颌增益和视线目标。lip 曲面分别计算上下唇和牙齿位置，yell 控制喊叫时的拉伸。body.h 包含手工表演关键帧与弹性手臂。room.h 构建直播间。age.h 构建观众的一生，shy、smile 和 gasp 分别控制歪头、微笑和长胡子时的惊讶。
- voice.m4a 是本地复现所需原声。mouth.txt 已预计算，按帧记录嘴部开合。可选用 Python 3 执行 python sync.py voice.m4a 重建。音频包络结合手工关键帧，未做音素识别。subs.ass 为中文字幕和两条虚构弹幕。
- 发布源码前请自行确认原声音频的使用权限。项目未连接任何远程仓库。

