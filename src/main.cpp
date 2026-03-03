/**
 * Bluey Agent - 主入口
 * 各模块见 include/*.h 与 src/*.cpp
 */
#include <M5CoreS3.h>
#include "config.h"
#include "i18n.h"
#include "agent_state.h"
#include "network.h"
#include "audio_tts.h"
#include "ui.h"
#include "bluey_face.h"
#include "intent.h"

void setup() {
    M5.begin();
    Serial.begin(115200);
    Serial.println("\n=================================");
    Serial.println("   Bluey Agent");
    Serial.println("=================================\n");

    setupDisplay();
    setupNetwork();
    setupAudio();
    uiSetupLVGL();

    intentRegisterBuiltinSkills();
    /* 在此可注册自定义技能：skillsRegister(&my_skill); */

    uiSetStoryCallback(tellStory);
    uiSetMusicPlayCallback(playOnXiaoAi);
    uiSetChatSubmitCallback(handleIntent);
    uiCreate();

    speakBluey(String(i18n_hello_start()));
    Serial.println("Ready.");
}

void loop() {
    M5.update();
    lv_timer_handler();

    if (audioTTSTick()) {
        /* 本段 TTS 播完，状态与 UI 已在 audio_tts 内更新 */
    }
    blueyFaceTick();

    switch (currentState) {
        case IDLE:
            checkWakeWord();
            break;
        case LISTENING:
            processVoiceInput();
            break;
        default:
            break;
    }
    delay(5);
}
