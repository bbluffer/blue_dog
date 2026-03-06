#include "config.h"
#include "i18n.h"
#include "network.h"
#include <M5CoreS3.h>
#include <WiFi.h>
#include <Preferences.h>
#include <string.h>

#define NVS_NAMESPACE  "wifi"
#define NVS_KEY_SSID   "ssid"
#define NVS_KEY_PASS   "pass"

static bool s_setup_done = false;

void setupDisplay(void) {
    M5.Lcd.setBrightness(128);
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.println("Bluey Agent");
}

bool networkLoadCredentials(String* ssid, String* pass) {
    Preferences prefs;
    if (!prefs.begin(NVS_NAMESPACE, true)) return false;
    String s = prefs.getString(NVS_KEY_SSID, "");
    String p = prefs.getString(NVS_KEY_PASS, "");
    prefs.end();
    if (ssid) *ssid = s;
    if (pass) *pass = p;
    return (s.length() > 0 && p.length() > 0);
}

void networkSaveCredentials(const char* ssid, const char* pass) {
    Preferences prefs;
    if (!prefs.begin(NVS_NAMESPACE, false)) return;
    prefs.putString(NVS_KEY_SSID, ssid ? ssid : "");
    prefs.putString(NVS_KEY_PASS, pass ? pass : "");
    prefs.end();
}

void networkConnect(const char* ssid, const char* pass) {
    if (!ssid || !pass) return;
    WiFi.begin(ssid, pass);
    Serial.print(i18n_wifi_connecting());
    Serial.print(" ");
    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry < 12) {
        delay(500);
        Serial.print(".");
        retry++;
    }
    Serial.println("");
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println(i18n_wifi_ok());
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        M5.Lcd.println(i18n_wifi_ok());
        M5.Lcd.println(WiFi.localIP());
    } else {
        Serial.println(i18n_wifi_fail());
        M5.Lcd.println(i18n_wifi_fail());
    }
}

void networkMarkSetupDone(void) {
    s_setup_done = true;
}

bool networkSetupComplete(void) {
    return s_setup_done;
}

void setupNetwork(void) {
    String ssid, pass;
    if (networkLoadCredentials(&ssid, &pass)) {
        networkConnect(ssid.c_str(), pass.c_str());
        s_setup_done = true;
        return;
    }
    /* 无 NVS 凭证时直接用 config.h 默认，不显示输入框 */
    if (strlen(WIFI_SSID) > 0 && strlen(WIFI_PASS) > 0) {
        networkConnect(WIFI_SSID, WIFI_PASS);
        networkSaveCredentials(WIFI_SSID, WIFI_PASS);
        s_setup_done = true;
    }
}
