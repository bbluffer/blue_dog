/**
 * 意图路由：基于 skills 注册表匹配并执行技能（讲故事/放音乐/聊天 + 自定义）
 */
#ifndef BLUE_DOG_INTENT_H
#define BLUE_DOG_INTENT_H

#include <Arduino.h>

/** 注册内置技能（故事、音乐、聊天），在 setup 中调用一次 */
void intentRegisterBuiltinSkills(void);

void handleIntent(String input);
void tellStory(void);
/** 开始语音输入（点麦克风按钮或唤醒词后调用） */
void intentStartListening(void);
void checkWakeWord(void);
void processVoiceInput(void);

#endif /* BLUE_DOG_INTENT_H */
