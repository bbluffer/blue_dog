/**
 * 语音输入：麦克风录音 + 云端 ASR
 * 唤醒词可自定义（默认「布鲁伊」），存 NVS；当前通过「语音」按钮进入聆听，后续可接离线 KWS。
 */
#ifndef BLUE_DOG_VOICE_H
#define BLUE_DOG_VOICE_H

#include <Arduino.h>

/** 初始化麦克风（I2S 输入），在 setup 中调用一次 */
bool voiceInit(void);

/** 获取当前唤醒词（NVS 或默认） */
void voiceGetWakeWord(char* out, size_t maxLen);

/** 设置自定义唤醒词并写入 NVS */
void voiceSetWakeWord(const char* word);

/** 开始录音，最长 ASR_RECORD_MS 毫秒 */
void voiceStartRecording(void);

/** 轮询录音，返回 true=仍在录，false=已结束（超时或满） */
bool voicePollRecording(void);

/** 获取已录数据指针与长度（仅在 voicePollRecording 返回 false 后有效），单位：字节 */
void voiceGetRecordedData(const uint8_t** data, size_t* len);

/** 停止录音并清空缓冲 */
void voiceStopRecording(void);

/** 将音频 POST 到云端 ASR，返回识别文本，空表示失败 */
String voiceAsrRequest(const uint8_t* data, size_t len);

/** 是否已启用 ASR（config 中 ASR_ENABLED） */
bool voiceAsrEnabled(void);

#endif /* BLUE_DOG_VOICE_H */
