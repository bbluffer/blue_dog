/**
 * 音频输出与 TTS（布鲁伊语音）
 */
#ifndef BLUE_DOG_AUDIO_TTS_H
#define BLUE_DOG_AUDIO_TTS_H

#include <Arduino.h>

void setupAudio(void);
void speakBluey(String text);

/** 在 loop 中调用：执行一次 TTS 播放 tick，返回 true 表示本段播放结束 */
bool audioTTSTick(void);

#endif /* BLUE_DOG_AUDIO_TTS_H */
