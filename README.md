# xiaozhi-cardputer-adv

小智 AI 聊天机器人 — M5Stack Cardputer ADV (2025 修订版) 移植。

基于 [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)，针对 Cardputer ADV 硬件进行了适配和 UI 定制。

## 硬件

| 项目 | 规格 |
|------|------|
| 主控 | ESP32-S3FN8 (无 PSRAM) |
| 音频 | ES8311 编解码器 + NS4150B 功放 |
| 显示 | ST7789 240×135 TFT |
| 麦克风 | ES8311 内置 ADC |
| 扬声器 | NS4150B 驱动 |

> Cardputer ADV 与原版 Cardputer 的主要区别：使用 ES8311 I2C 音频编解码器替代了原来的 PDM 麦克风 + 裸 I2S 功放方案。

## UI 界面

![UI](docs/images/cardputer-adv-booted.jpeg)

- **背景图**：自定义聊天背景 (`ui.jpg`)
- **左侧信息栏**（绿色字体）：
  - `standby` / `listening` — 设备状态
  - `HH:MM` — 实时时间
  - `Jun 06` — 英文日期
  - `DeepSeek` — AI 模型标识

## 操作方法

| 操作 | 功能 |
|------|------|
| **按住 G0** | 按住说话（Push-to-Talk） |
| **双击 G0** | 唤醒 AI 助手 |

> ⚠️ 由于 ESP32-S3FN8 无 PSRAM，板载唤醒词（“你好小智”）不可用。请使用按键操作。

## 构建与烧录

### 环境要求

- [ESP-IDF v5.5](https://docs.espressif.com/projects/esp-idf/zh_CN/latest/esp32s3/)
- PowerShell (Windows)

### 构建步骤

```powershell
# 1. 激活 ESP-IDF 环境
. D:\esp-idf-v5.5\export.ps1

# 2. 进入项目目录
cd xiaozhi-cardputer-adv

# 3. 设置目标芯片（首次）
idf.py set-target esp32s3

# 4. 选择板卡：运行 menuconfig，进入 "Xiaozhi Assistant" → "Board Type" → 选择 "cardputer"
idf.py menuconfig

# 5. 构建
idf.py build

# 6. 烧录（将 COM4 替换为实际端口）
idf.py -p COM4 flash
```

### 自定义背景图

将你自己的 240×135 图片转换为 RGB565 格式的 C 数组，替换 `main/display/lvgl_display/ui_bg_img.c`。

## 引脚映射

| 功能 | GPIO |
|------|------|
| I2C SDA (ES8311) | 8 |
| I2C SCL (ES8311) | 9 |
| I2S BCLK | 41 |
| I2S WS | 43 |
| I2S DOUT (扬声器) | 42 |
| I2S DIN (麦克风) | 46 |
| SPI MOSI (显示) | 35 |
| SPI SCK (显示) | 36 |
| SPI DC (显示) | 34 |
| SPI CS (显示) | 37 |
| 显示复位 | 33 |
| 背光 | 38 |
| G0 按钮 | 0 |

## 技术架构

- **通信协议**：MQTT + UDP / WebSocket
- **音频编解码**：OPUS
- **AI 引擎**：DeepSeek / Qwen 等大模型
- **语音识别**：流式 ASR
- **语音合成**：TTS
- **设备控制**：MCP 协议（音量、亮度、主题等）

## 致谢

- 上游项目：[78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32)
- Cardputer 移植：[grvmind/xiaozhi-cardputer](https://github.com/grvmind/xiaozhi-cardputer)

## License

MIT
