# 训练工程（TTS）

本目录与根目录的 **烧录工程**（固件）分离，目前仅保留 **Edge TTS** 相关脚本，供设备直接联网合成语音（无需自训练、无需树莓派）。

## 目录说明

| 目录 | 说明 |
|------|------|
| **根目录** `../` | **烧录工程**：M5Stack CoreS3 固件，编译与烧录见根目录 README。 |
| **`training/bluey_to_piper/`** | **Edge TTS**：试听脚本 `test_tts.py`、设备用代理 `edge_tts_proxy.py`，详见其内 [README.md](bluey_to_piper/README.md)。 |

## 使用简述

1. 进入 `bluey_to_piper/`，`pip install -r requirements.txt`。
2. 用 `test_tts.py` 单独试听、选音色。
3. 用 `edge_tts_proxy.py` 在本机起代理，设备将 `config.h` 中 `TTS_SERVER_URL` 指到该代理即可播放。
