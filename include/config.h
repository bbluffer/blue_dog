/**
 * Bluey Agent 统一配置
 * 烧录前请在此修改为你的实际参数。
 */
#ifndef BLUE_DOG_CONFIG_H
#define BLUE_DOG_CONFIG_H

// ---------- 语言 Language ----------
#define LANG_ZH  1   /* 1=中文 0=English */
#define LANG_EN  0   /* 英文时改为 LANG_ZH 0, LANG_EN 1 */

// ---------- WiFi（首次开机无保存时会在屏幕输入并写入 NVS，此处可留空） ----------
#define WIFI_SSID       "CIMC Wetrans"
#define WIFI_PASS       "cimc_123456"

// ---------- Moonshot 对话 (月之暗面) ----------
#define MOONSHOT_API_KEY   "sk-你的API密钥"
#define MOONSHOT_API_URL   "https://api.moonshot.cn/v1/chat/completions"

// ---------- TTS 语音（Edge TTS 代理，见 training/bluey_to_piper/edge_tts_proxy.py） ----------
#define TTS_SERVER_URL     "http://192.168.1.100:8765"
// 可选：指定 Edge 音色，留空用代理默认。例如 "zh-CN-YunxiaNeural" / "en-US-JennyNeural"
#define TTS_VOICE          "zh-CN-YunxiaNeural"

// ---------- 小爱音箱 (QQ 音乐 / DLNA) ----------
#define XIAOAI_IP          "192.168.1.105"
#define XIAOAI_PORT        6095

// ---------- 语音识别（唤醒词 + 云端 ASR） ----------
#define ASR_ENABLED        0   /* 1=启用 0=先注掉不连（调试用） */
#define ASR_RECORD_MS      4000
/* 云端 ASR：POST 音频到该 URL，响应为 JSON {"text":"..."} 或纯文本。可自建代理调 Whisper/百度等 */
#define ASR_HTTP_URL       "http://192.168.1.100:9000/asr"
/* 默认唤醒词（可后续在设置里改为自定义，存 NVS） */
#define WAKE_WORD_DEFAULT  "布鲁伊"

// ---------- 表情调试（串口输入不了时可改用自动轮播） ----------
#define FACE_DEBUG_AUTO_CYCLE  1   /* 1=每 3 秒自动切换表情，方便看效果；0=关闭 */

#endif /* BLUE_DOG_CONFIG_H */
