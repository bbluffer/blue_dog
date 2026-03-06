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
#include "xiaoai.h"
#include "voice.h"

void setup() {
    Serial.begin(115200);
    Serial.println("\n=================================");
    Serial.println("   Bluey Agent");
    Serial.println("=================================\n");

    M5.begin();
    Serial.println("[setup] M5.begin() OK");

    setupDisplay();
    Serial.println("[setup] setupDisplay() OK");

    setupAudio();
    Serial.println("[setup] setupAudio() OK");

    if (voiceInit()) {
        Serial.println("[setup] voiceInit() OK");
    } else {
        Serial.println("[setup] voiceInit() FAIL");
    }

    uiSetupLVGL();
    Serial.println("[setup] uiSetupLVGL() OK");

#if !FACE_DEBUG_AUTO_CYCLE
    setupNetwork();
    Serial.println("[setup] setupNetwork() OK");
#endif

    intentRegisterBuiltinSkills();
    Serial.println("[setup] intentRegisterBuiltinSkills() OK");

    uiSetStoryCallback(tellStory);
    uiSetMusicPlayCallback(playOnXiaoAi);
    uiSetChatSubmitCallback(handleIntent);
    uiSetVoiceClickCallback(intentStartListening);
    Serial.println("[setup] callbacks OK");

    uiCreate();
    Serial.println("[setup] uiCreate() OK");

    Serial.println("Ready.");
    Serial.print("FACE_DEBUG_AUTO_CYCLE=");
    Serial.println(FACE_DEBUG_AUTO_CYCLE);
#if FACE_DEBUG_AUTO_CYCLE
    Serial.println("表情调试: 自动轮播 中性->开心->难过->困->生气 (3秒/个)");
#else
    Serial.println("表情调试: 串口发 0~4 或 n/h/s/p/a 切换表情");
    /* 开机播欢迎语（会连 TTS 服务器，可能阻塞/失败） */
    speakBluey(String(i18n_hello_start()));
#endif
}

static void checkSerialExpression(void) {
    if (!Serial.available()) return;
    int c = Serial.read();
    /* 忽略换行，清空本行剩余字符 */
    while (Serial.available() && (c == '\n' || c == '\r')) c = Serial.read();
    if (c == '\n' || c == '\r') return;
    face_expression_t exp = FACE_NEUTRAL;
    if (c == '0' || c == 'n' || c == 'N') exp = FACE_NEUTRAL;
    else if (c == '1' || c == 'h' || c == 'H') exp = FACE_HAPPY;
    else if (c == '2' || c == 's' || c == 'S') exp = FACE_SAD;
    else if (c == '3' || c == 'p' || c == 'P') exp = FACE_SLEEPY;
    else if (c == '4' || c == 'a' || c == 'A') exp = FACE_ANGRY;
    else {
        Serial.print("?(key="); Serial.print((char)c); Serial.println(") 0~4 or n/h/s/p/a");
        while (Serial.available()) Serial.read();
        return;
    }
    while (Serial.available()) Serial.read();
    blueyFaceSetExpression(exp);
    Serial.print("Expression: "); Serial.println((int)exp);
}

void loop() {
    static bool once = true;
    if (once) {
        once = false;
        Serial.println("[loop] started");
    }
    M5.update();
    lv_timer_handler();

#if FACE_DEBUG_AUTO_CYCLE
    /* 不依赖串口输入：首次立即切一次，之后每 3 秒切到下一个表情 */
    {
        static uint32_t last = 0;
        static int idx = 0;
        static bool first = true;
        uint32_t now = millis();
        int delay_ms = (first ? 0 : 3000);
        if (first || (int32_t)(now - last) >= delay_ms) {
            if (first) first = false;
            last = now;
            face_expression_t tbl[] = { FACE_NEUTRAL, FACE_HAPPY, FACE_SAD, FACE_SLEEPY, FACE_ANGRY };
            blueyFaceSetExpression(tbl[idx]);
            Serial.print("[轮播] Expression: "); Serial.println(idx);
            idx = (idx + 1) % 5;
        }
    }
#else
    checkSerialExpression();
#endif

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
