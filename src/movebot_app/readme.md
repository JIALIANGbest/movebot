1. 安装语音合成库：
espeak-ng 是一个 开源的文本转语音 (TTS, Text-to-Speech) 引擎，它是早期 espeak 的改进版。
主要特点：
支持 多语言（包括中文、英文、日语、韩语等上百种语言和方言）。
占用资源少，适合在 嵌入式设备 或 机器人系统 中使用。
在 Linux、Windows、Android 等平台上都能运行。
常和 ROS 语音播报 一起用，比如导航时播报“开始导航到目标点”。

```shell
sudo apt install espeak-ng
```