#include "config.h"
#include "i18n.h"
#include "agent_state.h"
#include "audio_tts.h"
#include "ui.h"
#include "bluey_face.h"
#include <string.h>
#include <AudioFileSourceHTTPStream.h>
#include <AudioFileSourceBuffer.h>
#include <AudioGeneratorMP3.h>
#include <AudioOutputI2S.h>

static AudioGeneratorMP3 *mp3 = nullptr;
static AudioFileSourceHTTPStream *file = nullptr;
static AudioFileSourceBuffer *buff = nullptr;
static AudioOutputI2S *out = nullptr;

static String urlEncode(String str) {
    String encoded = "";
    for (int i = 0; i < str.length(); i++) {
        char c = str.charAt(i);
        if (c == ' ') encoded += "%20";
        else if (isalnum(c)) encoded += c;
        else { encoded += "%"; encoded += String(c, HEX); }
    }
    return encoded;
}

void setupAudio(void) {
    out = new AudioOutputI2S();
    out->SetPinout(34, 33, 13);
    out->SetGain(0.3);
    Serial.println("Audio OK");
}

void speakBluey(String text) {
    setAgentState(SPEAKING);
    uiUpdateState(String(i18n_speaking()));
    blueyFaceOnSpeakStart();
    Serial.println("[Bluey]: " + text);

    // Edge TTS 代理：GET ?text=...&text_language=zh|en [&voice=...]
    String url = String(TTS_SERVER_URL) + "/?text=" + urlEncode(text)
                 + (LANG_ZH ? "&text_language=zh" : "&text_language=en");
#ifdef TTS_VOICE
    if (strlen(TTS_VOICE) > 0)
        url += String("&voice=") + String(TTS_VOICE);
#endif
    file = new AudioFileSourceHTTPStream(url.c_str());
    buff = new AudioFileSourceBuffer(file, 2048);
    mp3 = new AudioGeneratorMP3();

    if (mp3->begin(buff, out)) {
        Serial.println("TTS playing");
    } else {
        Serial.println("TTS failed");
        setAgentState(IDLE);
    }
}

bool audioTTSTick(void) {
    if (!mp3 || !mp3->isRunning()) return false;
    if (mp3->loop()) return false;
    mp3->stop();
    setAgentState(IDLE);
    uiUpdateState(String(i18n_idle()));
    blueyFaceOnSpeakEnd();
    return true;
}
