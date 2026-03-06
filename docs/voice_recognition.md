# 语音识别（当前状态与扩展方式）

## CoreS3 是否“自带”语音识别？

**结论：硬件能采音，但芯片和本工程固件里都没有内置语音识别。**

| 层面 | 说明 |
|------|------|
| **硬件** | CoreS3 自带**双麦克风（ES7210）**和扬声器，可以录音、放音，**没有**集成 ASR 芯片。 |
| **芯片** | ESP32-S3 是通用 MCU，**没有**出厂内置的语音识别固件或专用加速器。 |
| **M5 官方“语音固件”** | M5 提供**另一套完整固件**（小智 / 小灵 / OpenAI 语音助手等），用 **M5Burner** 烧录后，设备变成“语音助手”：唤醒词（如“你好小智”）+ 云端对话都做好。这是**替换整机固件**的用法，和本工程（Bluey Agent）是**二选一**：烧了官方语音固件就**不是**跑我们这份代码了。 |
| **本工程固件** | 我们用的是 **PlatformIO/Arduino 自编固件**，**没有**集成任何 ASR 或唤醒词，所以目前只有“触摸屏输入”，语音需自己接到 `checkWakeWord()` / `processVoiceInput()`。 |

若你**不想改代码、只想用官方语音**：用 M5Burner 烧录「小智语音助手 for CoreS3」等固件即可，但会替换掉当前布鲁伊 Agent。  
若你**要保留本工程**又想要语音：需要在本工程里自己接唤醒 + ASR（见下文）。

---

## 当前实现状态（本工程 + 语音）

已接入**云端 ASR + 可配置唤醒词**，通过**语音按钮**进入聆听：

| 模块 | 说明 |
|------|------|
| **config.h** | `ASR_ENABLED`、`ASR_HTTP_URL`、`ASR_RECORD_MS`、`WAKE_WORD_DEFAULT`（默认「布鲁伊」） |
| **voice.h/cpp** | 麦克风 I2S 录音（CoreS3 ES7210）、`voiceAsrRequest()` 将 PCM POST 到云端、唤醒词读/写 NVS（可自定义） |
| **intent.cpp** | `processVoiceInput()`：录音 → 上传 ASR → 若结果带唤醒词则去掉 → `handleIntent(文本)`；`checkWakeWord()` 仍预留离线唤醒 |
| **UI** | 主界面右上角 **🎤** 按钮，点击即 `intentStartListening()` 进入聆听 |

**唤醒词**：默认 `WAKE_WORD_DEFAULT`（布鲁伊），可通过 `voiceSetWakeWord()` 写入 NVS 自定义；识别结果若以唤醒词开头会自动去掉再交给意图。

---

## 架构上的接法（推荐流程）

1. **唤醒**（在 `checkWakeWord()` 里）  
   - 检测到唤醒词（如“布鲁伊”“小蓝”）→ 把 `currentState` 设为 `LISTENING`，可选：`uiUpdateState("在听…")`、开麦克风。
2. **识别**（在 `processVoiceInput()` 里）  
   - 在 `LISTENING` 状态下：用麦克风采音 → 送进 ASR（语音转文字）→ 得到一句文本。
3. **执行**  
   - 调用 `handleIntent(识别结果)`，后续就和“聊天框里输入文字”一样走技能路由（讲故事/音乐/聊天等）。

---

## 可选实现方式

### 1. 离线唤醒词 + 云端 ASR（常见做法）

- **唤醒**：用离线模块或库做“唤醒词检测”，不联网即可从待机进入聆听。  
  - 硬件：如 LD3320 模块（串口/SPI 输出唤醒事件）。  
  - 软件：ESP32 上可用关键词检测库（如 platformio 里注释掉的 `ESP32-KWS`），在 `checkWakeWord()` 里轮询或回调，检测到后 `setAgentState(LISTENING)`。
- **识别**：CoreS3 自带双麦（ES7210），用 I2S 采 PCM，把音频发到云端做 ASR。  
  - 可选服务：百度短语音、阿里一句话、讯飞、OpenAI Whisper API 等；设备端用 HTTP 上传音频，解析返回文本后调用 `handleIntent(text)`。

### 2. 纯云端（无离线唤醒）

- 例如：长按某键或点“语音”按钮 → 设为 `LISTENING`，开始录音并上传到云端 ASR，拿到文本后 `handleIntent(text)`。  
- 唤醒逻辑可放在 `checkWakeWord()` 里（如检测按键），`processVoiceInput()` 里只做“录一段 → 送 ASR → 得到文字 → 调用 handleIntent”。

### 3. 全离线（设备端 ASR）

- 在 ESP32 上跑轻量级 ASR 模型（如 Vosk 的嵌入式版本、或厂商提供的离线引擎），麦克风 → 本地识别 → 文本 → `handleIntent(text)`。  
- 受算力和内存限制，一般只做简单命令词或短句，适合“讲故事”“放音乐”等固定句式。

---

## 本地配置与云端 ASR

- **config.h**：`ASR_HTTP_URL` 设为你的 ASR 服务地址（与设备同网），例如 `http://192.168.1.100:9000/asr`。
- **ASR 服务约定**：设备 POST 原始 PCM（16kHz、16bit、单声道），请求头可选 `X-Audio-Rate: 16000`；响应为 JSON `{"text": "识别结果"}` 或纯文本。
- **示例代理**：在电脑上运行 `training/asr_proxy.py`（`pip install flask openai-whisper`），可将设备上传的音频用 Whisper 转成文字并返回，例如：  
  `python asr_proxy.py --port 9000 --whisper base`
- **自定义唤醒词**：代码中调用 `voiceSetWakeWord("你的唤醒词")` 会写入 NVS，下次开机生效；默认从 `WAKE_WORD_DEFAULT` 读取。

## 代码接入口小结

- **开始听**：点 UI 上的 🎤 会调 `intentStartListening()`；后续若接离线唤醒，在 **`checkWakeWord()`** 里检测到唤醒词后同样调 `intentStartListening()`。
- **录音与识别**：**`processVoiceInput()`** 中完成录音 → `voiceAsrRequest()` 上传 → 去掉句首唤醒词 → `handleIntent(文本)`。
