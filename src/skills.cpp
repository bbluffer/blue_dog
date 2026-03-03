#include "skills.h"
#include "config.h"
#include <string.h>

#define SKILLS_MAX  16

static const Skill* s_list[SKILLS_MAX];
static int s_count = 0;
static const char* s_default_chat_id = nullptr;

static bool matchKeywords(const String& input, const char* keywords) {
    if (!keywords || !*keywords) return false;
    String k = String(keywords);
    int start = 0;
    for (;;) {
        int comma = k.indexOf(',', start);
        String one = comma >= 0 ? k.substring(start, comma) : k.substring(start);
        one.trim();
        if (one.length() > 0 && input.indexOf(one) >= 0) return true;
        if (comma < 0) break;
        start = comma + 1;
    }
    return false;
}

bool skillsRegister(const Skill* s) {
    if (!s || s_count >= SKILLS_MAX) return false;
    s_list[s_count++] = s;
    return true;
}

int skillsFind(const String& input) {
    String lower = input;
    lower.toLowerCase();
    for (int i = 0; i < s_count; i++) {
        const Skill* sk = s_list[i];
        if (matchKeywords(input, sk->keywords_zh) || matchKeywords(lower, sk->keywords_en))
            return i;
    }
    return -1;
}

bool skillsExecute(int index, const String& input, String* reply) {
    if (index < 0 || index >= s_count) return false;
    const Skill* sk = s_list[index];
    return sk->run ? sk->run(input, reply) : false;
}

int skillsCount(void) {
    return s_count;
}

int skillsGetDefaultChatIndex(void) {
    if (!s_default_chat_id) return -1;
    for (int i = 0; i < s_count; i++) {
        if (s_list[i]->id && strcmp(s_list[i]->id, s_default_chat_id) == 0)
            return i;
    }
    return -1;
}

void skillsSetDefaultChatId(const char* id) {
    s_default_chat_id = id;
}
