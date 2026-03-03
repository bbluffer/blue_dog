#include "config.h"
#include "i18n.h"
#include "network.h"
#include <M5CoreS3.h>
#include <WiFi.h>

void setupDisplay(void) {
    M5.Lcd.setBrightness(128);
    M5.Lcd.fillScreen(BLACK);
    M5.Lcd.setTextColor(WHITE);
    M5.Lcd.setTextSize(2);
    M5.Lcd.setCursor(10, 10);
    M5.Lcd.println("Bluey Agent");
}

void setupNetwork(void) {
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    Serial.print(i18n_wifi_connecting());
    Serial.print(" ");
    
    int retry = 0;
    while (WiFi.status() != WL_CONNECTED && retry < 20) {
        delay(500);
        Serial.print(".");
        retry++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
        Serial.println("");
        Serial.println(i18n_wifi_ok());
        Serial.print("IP: ");
        Serial.println(WiFi.localIP());
        M5.Lcd.println(i18n_wifi_ok());
        M5.Lcd.println(WiFi.localIP());
    } else {
        Serial.println("");
        Serial.println(i18n_wifi_fail());
        M5.Lcd.println(i18n_wifi_fail());
    }
}
