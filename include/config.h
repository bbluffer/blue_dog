/**
 * Bluey Agent 统一配置
 * 烧录前请在此修改为你的实际参数。
 */
#ifndef BLUE_DOG_CONFIG_H
#define BLUE_DOG_CONFIG_H

// ---------- 语言 Language ----------
#define LANG_ZH  1   /* 1=中文 0=English */
#define LANG_EN  0   /* 英文时改为 LANG_ZH 0, LANG_EN 1 */

// ---------- WiFi ----------
#define WIFI_SSID       "你的WiFi名称"
#define WIFI_PASS       "你的WiFi密码"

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

#endif /* BLUE_DOG_CONFIG_H */
