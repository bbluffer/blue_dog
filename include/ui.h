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

void uiShowMusicInput(void);
void uiShowChatInput(void);

#endif /* BLUE_DOG_UI_H */
