#include "config.h"
#include "i18n.h"
#include <Arduino.h>

#define _ZH(S) (LANG_ZH ? (S) : "")
#define _EN(S) (LANG_EN ? (S) : "")
#define PICK(Z,E) (LANG_ZH ? (Z) : (E))

const char* i18n_idle(void) { return PICK("待机", "Idle"); }
const char* i18n_speaking(void) { return PICK("说话中...", "Speaking..."); }
const char* i18n_thinking(void) { return PICK("思考中...", "Thinking..."); }
const char* i18n_listening(void) { return PICK("在听…", "Listening…"); }
const char* i18n_telling_story(void) { return PICK("讲故事...", "Telling story..."); }
const char* i18n_playing_music(void) { return PICK("播放音乐", "Playing music"); }

const char* i18n_title(void) { return "🐾 Bluey Agent"; }
const char* i18n_btn_story(void) { return PICK("📖\n故事", "📖\nStory"); }
const char* i18n_btn_music(void) { return PICK("🎵\n音乐", "🎵\nMusic"); }
const char* i18n_btn_chat(void) { return PICK("💬\n聊天", "💬\nChat"); }
const char* i18n_btn_play(void) { return PICK("播放", "Play"); }
const char* i18n_btn_send(void) { return PICK("发送", "Send"); }

const char* i18n_placeholder_music(void) { return PICK("输入歌名，如：小星星", "Enter song, e.g. Twinkle"); }
const char* i18n_placeholder_chat(void) { return PICK("说点什么吧～", "Say something..."); }

const char* i18n_hello_start(void) { return PICK("嗨！我是布鲁伊，很高兴见到你！", "Hi! I'm Bluey, nice to meet you!"); }
const char* i18n_cant_find_song(void) { return PICK("哎呀，找不到这首歌呢", "Oops, can't find that song"); }
const char* i18n_ok_play(void) { return PICK("好的，我来播放", "Okay, playing"); }
const char* i18n_story_intro(void) { return PICK("我来给你讲个故事吧！", "Let me tell you a story!"); }

const char* i18n_wifi_connecting(void) { return PICK("连接WiFi", "Connecting WiFi"); }
const char* i18n_wifi_ok(void) { return PICK("WiFi已连接", "WiFi connected"); }
const char* i18n_wifi_fail(void) { return PICK("WiFi连接失败", "WiFi failed"); }

const char* i18n_wifi_setup_title(void) { return PICK("WiFi 设置", "WiFi Setup"); }
const char* i18n_wifi_ssid_hint(void) { return PICK("WiFi 名称", "SSID"); }
const char* i18n_wifi_pass_hint(void) { return PICK("密码", "Password"); }
const char* i18n_wifi_save_btn(void) { return PICK("保存并连接", "Save & Connect"); }

// 需要拼接 "播放: xxx" / "Playing: xxx"，调用方用 String 拼
const char* i18n_play_label(const char* name) {
    (void)name;
    return PICK("播放: ", "Playing: ");
}
