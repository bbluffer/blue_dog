/**
 * LVGL 主界面、状态栏、弹窗
 */
#ifndef BLUE_DOG_UI_H
#define BLUE_DOG_UI_H

#include <Arduino.h>

void uiSetupLVGL(void);
void uiCreate(void);

void uiUpdateState(String state);
void uiShowMusicControl(const char* songName);

/** 注册按钮/弹窗回调（在 uiCreate 前调用） */
void uiSetStoryCallback(void (*cb)(void));
void uiSetMusicPlayCallback(void (*cb)(String));
void uiSetChatSubmitCallback(void (*cb)(String));
/** 点击语音按钮时调用（进入聆听状态） */
void uiSetVoiceClickCallback(void (*cb)(void));

void uiShowMusicInput(void);
void uiShowChatInput(void);

/** 首次开机无 WiFi 凭证时：显示 SSID/密码输入界面；保存时调用 onSaved(ssid, pass) */
typedef void (*WifiSetupSavedFn)(const char* ssid, const char* pass);
void uiSetWifiSetupCallback(WifiSetupSavedFn cb);
void uiShowWifiSetupScreen(void);

#endif /* BLUE_DOG_UI_H */
