/**
 * 麦克风 I2S 录音 + 唤醒词 NVS + 云端 ASR 请求
 * CoreS3: ES7210 麦克风 DATA=GPIO14, BCLK=34, LRCK=33
 */
#include "config.h"
#include "voice.h"
#include <driver/i2s.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <string.h>

#define I2S_PORT          I2S_NUM_0
#define SAMPLE_RATE       16000
#define BITS_PER_SAMPLE   16
#define RECORD_CHANNELS   1
#define CORE_S3_BCK       34
#define CORE_S3_WS        33
#define CORE_S3_DATA_IN   14

#define NVS_VOICE         "voice"
#define NVS_WAKE_WORD     "wake"

static uint8_t* s_recordBuf = nullptr;
static size_t s_recordBufSize = 0;
static size_t s_recordedLen = 0;
static uint32_t s_recordEndMs = 0;
static bool s_recording = false;

static bool i2sMicInit(void) {
    i2s_config_t cfg = {};
    cfg.mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_RX);
    cfg.sample_rate = SAMPLE_RATE;
    cfg.bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT;
    cfg.channel_format = I2S_CHANNEL_FMT_ONLY_LEFT;
    cfg.communication_format = I2S_COMM_FORMAT_STAND_I2S;
    cfg.intr_alloc_flags = ESP_INTR_FLAG_LEVEL1;
    cfg.dma_buf_count = 8;
    cfg.dma_buf_len = 1024;
    cfg.use_apll = false;
    if (i2s_driver_install(I2S_PORT, &cfg, 0, NULL) != ESP_OK) return false;
    i2s_pin_config_t pin = {};
    pin.bck_io_num = CORE_S3_BCK;
    pin.ws_io_num = CORE_S3_WS;
    pin.data_in_num = CORE_S3_DATA_IN;
    pin.data_out_num = I2S_PIN_NO_CHANGE;
    i2s_set_pin(I2S_PORT, &pin);
    return true;
}

bool voiceInit(void) {
#if !ASR_ENABLED
    return true;
#endif
    const size_t need = (size_t)(SAMPLE_RATE * (BITS_PER_SAMPLE / 8) * (ASR_RECORD_MS / 1000.0));
    s_recordBufSize = need;
    s_recordBuf = (uint8_t*)heap_caps_malloc(need, MALLOC_CAP_SPIRAM);
    if (!s_recordBuf) s_recordBuf = (uint8_t*)malloc(need);
    if (!s_recordBuf) return false;
    return i2sMicInit();
}

void voiceGetWakeWord(char* out, size_t maxLen) {
    Preferences prefs;
    if (out && maxLen) out[0] = '\0';
    if (prefs.begin(NVS_VOICE, true)) {
        String s = prefs.getString(NVS_WAKE_WORD, "");
        prefs.end();
        if (s.length() > 0) {
            strncpy(out, s.c_str(), maxLen - 1);
            out[maxLen - 1] = '\0';
            return;
        }
    }
    if (out && maxLen) strncpy(out, WAKE_WORD_DEFAULT, maxLen - 1);
    if (out && maxLen) out[maxLen - 1] = '\0';
}

void voiceSetWakeWord(const char* word) {
    Preferences prefs;
    if (!prefs.begin(NVS_VOICE, false)) return;
    prefs.putString(NVS_WAKE_WORD, word ? word : "");
    prefs.end();
}

void voiceStartRecording(void) {
    if (!s_recordBuf) return;
    s_recordedLen = 0;
    s_recordEndMs = millis() + ASR_RECORD_MS;
    s_recording = true;
    i2s_zero_dma_buffer(I2S_PORT);
}

bool voicePollRecording(void) {
    if (!s_recording || !s_recordBuf) return false;
    if (millis() >= s_recordEndMs) { s_recording = false; return false; }
    size_t toRead = 1024;
    if (s_recordedLen + toRead > s_recordBufSize) toRead = s_recordBufSize - s_recordedLen;
    if (toRead == 0) { s_recording = false; return false; }
    size_t readBytes = 0;
    i2s_read(I2S_PORT, s_recordBuf + s_recordedLen, toRead, &readBytes, 0);
    s_recordedLen += readBytes;
    if (s_recordedLen >= s_recordBufSize) s_recording = false;
    return s_recording;
}

void voiceGetRecordedData(const uint8_t** data, size_t* len) {
    if (data) *data = s_recordBuf;
    if (len) *len = s_recordedLen;
}

void voiceStopRecording(void) {
    s_recording = false;
    s_recordedLen = 0;
}

String voiceAsrRequest(const uint8_t* data, size_t len) {
#if !ASR_ENABLED
    (void)data; (void)len;
    return String();
#endif
    if (!data || len == 0) return String();
    HTTPClient http;
    http.begin(ASR_HTTP_URL);
    http.addHeader("Content-Type", "application/octet-stream");
    http.addHeader("X-Audio-Rate", String(SAMPLE_RATE));
    http.addHeader("X-Audio-Bits", "16");
    int code = http.POST(const_cast<uint8_t*>(data), len);
    String resp = http.getString();
    http.end();
    if (code != 200) {
        Serial.println("ASR HTTP " + String(code));
        return String();
    }
    resp.trim();
    if (resp.startsWith("{")) {
        DynamicJsonDocument doc(512);
        if (deserializeJson(doc, resp) == DeserializationError::Ok && doc.containsKey("text"))
            return doc["text"].as<String>();
    }
    return resp;
}

bool voiceAsrEnabled(void) {
#if ASR_ENABLED
    return true;
#else
    return false;
#endif
}
