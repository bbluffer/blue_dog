#include "config.h"
#include "i18n.h"
#include "agent_state.h"
#include "audio_tts.h"
#include "ui.h"
#include "moonshot.h"
#include "xiaoai.h"
#include "skills.h"
#include "intent.h"

static String extractSongName(String input) {
    input.replace("播放", "");
    input.replace("放一首", "");
    input.replace("放", "");
    input.replace("音乐", "");
    input.replace("music", "");
    input.replace("play", "");
    input.trim();
    if (input.length() == 0) input = (LANG_ZH ? "热门歌曲" : "Popular");
    return input;
}

static bool storyHandler(const String& input, String* reply) {
    (void)input;
    (void)reply;
    tellStory();
    return true;
}

static bool musicHandler(const String& input, String* reply) {
    (void)reply;
    playOnXiaoAi(extractSongName(input));
    return true;
}

static bool chatHandler(const String& input, String* reply) {
    String out = callMoonshot(input);
    if (out.length() > 0) {
        speakBluey(out);
        if (reply) *reply = out;
        return true;
    }
    setAgentState(IDLE);
    uiUpdateState(String(i18n_idle()));
    return false;
}

static const Skill SKILL_STORY = {
    "story",
    "故事",
    "Story",
    "故事,讲个",
    "story,tell",
    storyHandler,
    "讲一个布鲁伊风格的儿童故事"
};

static const Skill SKILL_MUSIC = {
    "music",
    "音乐",
    "Music",
    "音乐,播放,放",
    "music,play",
    musicHandler,
    "播放指定歌曲或音乐"
};

static const Skill SKILL_CHAT = {
    "chat",
    "聊天",
    "Chat",
    "",
    "",
    chatHandler,
    "与布鲁伊对话、问答、学知识"
};

void intentRegisterBuiltinSkills(void) {
    skillsRegister(&SKILL_STORY);
    skillsRegister(&SKILL_MUSIC);
    skillsRegister(&SKILL_CHAT);
    skillsSetDefaultChatId("chat");
}

void handleIntent(String input) {
    input.trim();
    if (input.length() == 0) return;
    setAgentState(THINKING);
    uiUpdateState(String(i18n_thinking()));

    int idx = skillsFind(input);
    if (idx < 0) idx = skillsGetDefaultChatIndex();
    if (idx < 0) {
        setAgentState(IDLE);
        uiUpdateState(String(i18n_idle()));
        return;
    }

    String reply;
    if (!skillsExecute(idx, input, &reply)) {
        setAgentState(IDLE);
        uiUpdateState(String(i18n_idle()));
    }
}

void tellStory(void) {
    setAgentState(TELLING_STORY);
    uiUpdateState(String(i18n_telling_story()));
#if LANG_ZH
    String prompt = "用布鲁伊(Bluey)的口吻讲一个3分钟的儿童故事，"
                   "主题是关于想象力和家庭游戏，语气活泼可爱。";
#else
    String prompt = "In Bluey's voice, tell a 3-minute children's story "
                    "about imagination and family play. Keep it playful and warm.";
#endif
    String story = callMoonshot(prompt);
    speakBluey(String(i18n_story_intro()));
    delay(1000);
    speakBluey(story);
}

void checkWakeWord(void) {
    (void)0;
}

void processVoiceInput(void) {
    (void)0;
}
