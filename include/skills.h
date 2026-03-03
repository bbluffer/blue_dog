/**
 * Agent 技能/工具扩展架构
 *
 * 所有可被用户触发的行为（讲故事、放音乐、聊天等）统一为 Skill。
 * 内置技能在 intent 中注册；自定义技能在 setup 中 skillsRegister() 即可。
 *
 * 扩展方式：
 *   1. 实现 SkillHandler：解析 input，执行逻辑，必要时写 reply 供 TTS 播报。
 *   2. 定义 Skill（id、中英文名、触发关键词、handler）。
 *   3. 在 setup() 里或自定义 init 中调用 skillsRegister(&skill)。
 *
 * 预留：description 可用于后续接入 LLM 的 function/tool 选择。
 */
#ifndef BLUE_DOG_SKILLS_H
#define BLUE_DOG_SKILLS_H

#include <Arduino.h>

/** 技能执行函数：input=用户输入，reply=可选回复文案（TTS）。返回 true 表示已处理。 */
typedef bool (*SkillHandler)(const String& input, String* reply);

/** 单条技能描述（关键词逗号分隔，中英文各一套用于匹配） */
struct Skill {
    const char* id;
    const char* name_zh;
    const char* name_en;
    const char* keywords_zh;   /* 如 "故事,讲个" */
    const char* keywords_en;  /* 如 "story,tell" */
    SkillHandler run;
    const char* description;  /* 预留：给 LLM 的 tool 描述，可填 NULL */
};

/** 注册一条技能，返回是否成功（满员则失败） */
bool skillsRegister(const Skill* s);

/** 根据用户输入匹配已注册技能，返回索引，未匹配返回 -1 */
int skillsFind(const String& input);

/** 执行指定索引的技能；reply 可为 NULL。返回是否执行成功 */
bool skillsExecute(int index, const String& input, String* reply);

/** 获取当前已注册技能数量 */
int skillsCount(void);

/** 获取默认“聊天”技能的索引（无其他匹配时使用），未注册则为 -1 */
int skillsGetDefaultChatIndex(void);

/** 设置默认聊天技能的 id（用于 skillsFind 未匹配时），传 NULL 则不清除 */
void skillsSetDefaultChatId(const char* id);

#endif /* BLUE_DOG_SKILLS_H */
