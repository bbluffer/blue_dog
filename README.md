# Bluey Agent - M5Stack CoreS3

在 M5Stack CoreS3 上运行的布鲁伊语音 Agent：讲故事（布鲁伊 TTS）、放音乐（小爱/QQ 音乐）、聊天/学知识（Moonshot）。

## 工程目录区分

| 目录 | 说明 |
|------|------|
| **根目录**（本 README 所在） | **烧录工程**：固件源码、PlatformIO 配置，编译与烧录到设备均在此进行。 |
| **`training/`** | **训练工程**：布鲁伊 TTS 训练相关（如从视频生成 Piper 训练数据），详见 [training/README.md](training/README.md)。 |

## 硬件

| 物品 | 说明 |
|------|------|
| M5Stack CoreS3 | 主控（ESP32-S3，8MB PSRAM） |
| USB-C 数据线 | 支持数据的线，用于烧录与供电 |
| 电脑 | Windows / Mac / Linux |

## 架构概览

- **用户交互**：触摸屏（故事 / 音乐 / 聊天按钮）、后续可接语音唤醒。
- **意图路由**：根据输入跳转到「讲故事」「放音乐」或「聊天」。
- **讲故事**：Moonshot 生成布鲁伊风格故事 → Edge TTS 代理合成语音 → 本机扬声器播放。
- **放音乐**：本机 TTS 说「好的，我来播放 xxx」→ 小爱音箱通过 DLNA 播放 QQ 音乐。
- **聊天/学知识**：用户输入 → Moonshot 回复 → Edge TTS 播放。

## 中英文双语

在 **`include/config.h`** 中切换界面与提示语语言：

- **中文**：`#define LANG_ZH 1`，`#define LANG_EN 0`
- **English**：`#define LANG_ZH 0`，`#define LANG_EN 1`

文案在 **`include/i18n.h`** 与 **`src/i18n.cpp`** 中维护；意图识别同时支持中英文关键词（如「故事」/「story」、「播放」/「play」）。

## 烧录前配置（必改）

在 **`include/config.h`** 中统一修改为你的实际配置：

```c
#define WIFI_SSID         "你的WiFi名称"
#define WIFI_PASS         "你的WiFi密码"
#define MOONSHOT_API_KEY  "sk-你的API密钥"
#define TTS_SERVER_URL    "http://192.168.1.100:8765"
#define TTS_VOICE         "zh-CN-YunxiaNeural"   /* 可选，Edge 音色 */
#define XIAOAI_IP         "192.168.1.105"
#define XIAOAI_PORT       6095
```

- **TTS**：使用 Edge TTS 代理。在电脑上运行 `training/bluey_to_piper/edge_tts_proxy.py`（需 `pip install edge-tts`），将 `TTS_SERVER_URL` 设为该机 IP 与端口（默认 8765），设备与电脑同一局域网即可。
- **小爱**：小爱音箱需与 CoreS3 同一 WiFi；IP 可在路由器或米家 App 中查看；播放 QQ 音乐需自建或使用可返回音乐 URL 的接口，并在代码中替换 `your-music-api.com` 的搜索逻辑。

## 编译与烧录

1. 用 VS Code + PlatformIO 打开本工程，或命令行：
   ```bash
   pio run -e m5stack-cores3
   pio run -e m5stack-cores3 -t upload
   ```
2. 串口：Windows 一般为 `COM3`，在 `platformio.ini` 中可修改 `upload_port`。
3. CoreS3 进入下载模式：长按侧面 **RST** 约 3 秒（绿灯亮）后再上传。

## 本地调试

### 方式一：串口打印（最省事）

1. 用 **USB 数据线** 连接 CoreS3 与电脑。
2. 在 VS Code 底部点 **Serial Monitor**（串口监视器），或：
   ```bash
   pio device monitor -e m5stack-cores3 -b 115200
   ```
3. 代码里用 `Serial.println("xxx");` 或 `Serial.printf("a=%d", a);` 打日志，运行后即可在监视器里看到输出。
4. `platformio.ini` 里已设 `-DCORE_DEBUG_LEVEL=3`，Arduino/ESP 核心库的调试信息也会输出。

### 方式二：断点调试（GDB）

CoreS3（ESP32-S3）支持 **内置 USB-JTAG**，用同一根 USB 线即可单步、断点。

1. **先编译**：在 VS Code 点 **Build**，或 `pio run -e m5stack-cores3`，保证生成 `firmware.elf`。
2. **连接设备**：USB 线接 CoreS3，确认设备管理器中出现对应 COM 口（如 COM3）。
3. **选调试配置**：左侧「运行和调试」里选：
   - **PIO Debug**：先执行 Pre-Debug（编译+烧录），再连 GDB 调试；
   - **PIO Debug (skip Pre-Debug)**：不烧录，只连上已运行的设备做调试；
   - **PIO Debug (without uploading)**：不自动烧录，适合固件已烧好、只反复断点看逻辑。
4. **下断点**：在代码行号左侧点击，出现红点即可。
5. **F5 启动调试**：连接成功后程序会在断点处停下，可查看变量、单步执行。

若提示找不到设备或 OpenOCD 报错：

- 确认 `platformio.ini` 里 `debug_port` / `upload_port` 与设备管理器中的 COM 口一致。
- 部分 CoreS3 需在烧录/调试前 **长按 RST 进入下载模式** 再试。
- 仍不行可先只用 **方式一** 靠 `Serial` 排查逻辑。

## 使用

- **故事**：点「📖 故事」→ 自动生成并播放布鲁伊风格故事。
- **音乐**：点「🎵 音乐」→ 输入歌名 → 点「播放」→ 小爱播放（需配置音乐源与 DLNA）。
- **聊天**：点「💬 聊天」→ 输入问题或“讲个故事”“播放小星星”等 → 点「发送」→ 意图路由到对应功能或与布鲁伊对话。

## 扩展技能（Skills）

所有“用户说一句话 → 执行一个动作”的能力都抽象为 **Skill**，便于加新能力而不改核心路由。

- **内置技能**：故事、音乐、聊天，在 `intent.cpp` 里以 `Skill` 注册，通过关键词（中英文）匹配。
- **自定义技能**：实现 `SkillHandler`，填好 `Skill`（id、名称、关键词、`run`、可选 `description`），在 **`main.cpp` 的 setup 里** 在 `intentRegisterBuiltinSkills()` 之后调用 `skillsRegister(&你的Skill)` 即可。
- **预留**：`Skill.description` 可留给后续 LLM 做 function/tool 选择，实现更智能的“选哪个工具、传什么参数”。

示例（在 `main.cpp` 或你的 `my_skills.cpp` 里）：

```cpp
#include "skills.h"
#include "audio_tts.h"

static bool myWeatherHandler(const String& input, String* reply) {
    // 解析 input，调用你的天气 API，把结果写进 reply
    if (reply) *reply = "今天北京晴，20度。";
    speakBluey(*reply);
    return true;
}

static const Skill SKILL_WEATHER = {
    "weather", "天气", "Weather",
    "天气,查天气", "weather",
    myWeatherHandler,
    "查询天气"
};

// 在 setup() 里：
intentRegisterBuiltinSkills();
skillsRegister(&SKILL_WEATHER);
```

详见 **`include/skills.h`** 注释。

## 可选扩展

- **语音唤醒**：接入 LD3320 或云端唤醒词后，在 `checkWakeWord()` / `processVoiceInput()` 中处理。
- **麦克风**：CoreS3 自带双麦（ES7210），可接云端 ASR 做语音输入。

## 模块结构（便于维护）

| 模块 | 头文件 | 源文件 | 说明 |
|------|--------|--------|------|
| 配置 | `config.h` | - | WiFi、API、TTS、小爱、语言 |
| 文案 | `i18n.h` | `i18n.cpp` | 中英文界面与提示语 |
| 状态 | `agent_state.h` | `agent_state.cpp` | 状态枚举与当前状态 |
| 网络 | `network.h` | `network.cpp` | 显示屏初始化、WiFi 连接 |
| 音频/TTS | `audio_tts.h` | `audio_tts.cpp` | I2S 初始化、布鲁伊 TTS 播放 |
| Moonshot | `moonshot.h` | `moonshot.cpp` | 对话/故事生成 API |
| 小爱 | `xiaoai.h` | `xiaoai.cpp` | 音乐播放、DLNA 控制 |
| **技能** | **`skills.h`** | **`skills.cpp`** | **技能注册 / 匹配 / 执行，扩展点** |
| 意图 | `intent.h` | `intent.cpp` | 内置技能注册、意图路由、讲故事 |
| 界面 | `ui.h` | `ui.cpp` | LVGL 主界面、状态栏、弹窗 |
| 布鲁伊脸 | `bluey_face.h` | `bluey_face.cpp` | 脸部与嘴巴动画、挥手爪 |

主入口仅做初始化和事件循环：**`src/main.cpp`**。

## 分区与依赖

- 分区表：`default_16MB.csv`（16MB Flash + SPIFFS）。
- 主要依赖：M5CoreS3、LVGL、ESP8266Audio、ArduinoJson；见 `platformio.ini` 的 `lib_deps`。
