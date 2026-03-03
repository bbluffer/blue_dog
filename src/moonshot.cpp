#include "config.h"
#include "moonshot.h"
#include <HTTPClient.h>
#include <ArduinoJson.h>

String callMoonshot(String prompt) {
    HTTPClient http;
    http.begin(MOONSHOT_API_URL);
    http.addHeader("Content-Type", "application/json");
    http.addHeader("Authorization", String("Bearer ") + MOONSHOT_API_KEY);

    const char* sys = 
#if LANG_ZH
        "你是布鲁伊(Bluey)，一只6岁的蓝色澳洲牧牛犬，"
        "性格活泼、充满想象力，喜欢用游戏的方式看待世界。"
        "你的回答要简短、童趣、积极向上。";
#else
        "You are Bluey, a 6-year-old blue heeler. "
        "You are playful, imaginative, and see the world through games. "
        "Keep replies short, fun, and positive.";
#endif

    DynamicJsonDocument doc(2048);
    doc["model"] = "moonshot-v1-8k";
    doc["messages"][0]["role"] = "system";
    doc["messages"][0]["content"] = sys;
    doc["messages"][1]["role"] = "user";
    doc["messages"][1]["content"] = prompt;
    doc["temperature"] = 0.8;

    String requestBody;
    serializeJson(doc, requestBody);
    int httpCode = http.POST(requestBody);
    String response = http.getString();
    http.end();

    DynamicJsonDocument respDoc(4096);
    deserializeJson(respDoc, response);
    String content = respDoc["choices"][0]["message"]["content"].as<String>();
    return content;
}
