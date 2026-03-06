/**
 * 中英文双语文案
 * 根据 config.h 中 LANG_ZH/LANG_EN 返回对应字符串。
 */
#ifndef BLUE_DOG_I18N_H
#define BLUE_DOG_I18N_H

// 状态栏
const char* i18n_idle(void);
const char* i18n_speaking(void);
const char* i18n_thinking(void);
const char* i18n_listening(void);  /* 在听… / Listening… */
const char* i18n_telling_story(void);
const char* i18n_playing_music(void);
const char* i18n_play_label(const char* name);  // "播放: xxx" / "Playing: xxx"

// 按钮与标题
const char* i18n_title(void);           // 🐾 Bluey Agent
const char* i18n_btn_story(void);        // 故事 / Story
const char* i18n_btn_music(void);        // 音乐 / Music
const char* i18n_btn_chat(void);        // 聊天 / Chat
const char* i18n_btn_play(void);        // 播放 / Play
const char* i18n_btn_send(void);        // 发送 / Send

// 弹窗占位
const char* i18n_placeholder_music(void);  // 输入歌名... / Enter song name...
const char* i18n_placeholder_chat(void);  // 说点什么吧～ / Say something...

// 提示语
const char* i18n_hello_start(void);     // 嗨！我是布鲁伊... / Hi! I'm Bluey...
const char* i18n_cant_find_song(void);  // 找不到这首歌 / Can't find that song
const char* i18n_ok_play(void);         // 好的，我来播放 / Okay, playing
const char* i18n_story_intro(void);     // 我来给你讲个故事吧！/ Let me tell you a story!

// 启动/网络（Serial 或简单 UI 用）
const char* i18n_wifi_connecting(void);
const char* i18n_wifi_ok(void);
const char* i18n_wifi_fail(void);

// WiFi 首次设置界面
const char* i18n_wifi_setup_title(void);   // WiFi 设置 / WiFi Setup
const char* i18n_wifi_ssid_hint(void);    // WiFi 名称 / SSID
const char* i18n_wifi_pass_hint(void);     // 密码 / Password
const char* i18n_wifi_save_btn(void);     // 保存并连接 / Save & Connect

#endif /* BLUE_DOG_I18N_H */
