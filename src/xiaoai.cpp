#include "config.h"
#include "i18n.h"
#include "agent_state.h"
#include "audio_tts.h"
#include "ui.h"
#include "xiaoai.h"
#include <HTTPClient.h>
#include <WiFiClient.h>
#include <ArduinoJson.h>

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

static void sendDLNACommand(String musicUrl) {
    WiFiClient client;
    String soapBody = "<?xml version=\"1.0\" encoding=\"utf-8\"?>"
        "<s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\" "
        "s:encodingStyle=\"http://schemas.xmlsoap.org/soap/encoding/\">"
        "<s:Body>"
        "<u:SetAVTransportURI xmlns:u=\"urn:schemas-upnp-org:service:AVTransport:1\">"
        "<InstanceID>0</InstanceID>"
        "<CurrentURI>" + musicUrl + "</CurrentURI>"
        "<CurrentURIMetaData>&lt;DIDL-Lite&gt;&lt;/DIDL-Lite&gt;</CurrentURIMetaData>"
        "</u:SetAVTransportURI>"
        "</s:Body>"
        "</s:Envelope>";
    String header = "POST /upnp/control/AVTransport HTTP/1.1\r\n";
    header += "Host: " + String(XIAOAI_IP) + ":" + String(XIAOAI_PORT) + "\r\n";
    header += "Content-Type: text/xml; charset=\"utf-8\"\r\n";
    header += "SOAPAction: \"urn:schemas-upnp-org:service:AVTransport:1#SetAVTransportURI\"\r\n";
    header += "Content-Length: " + String(soapBody.length()) + "\r\n";
    header += "Connection: close\r\n\r\n";

    if (client.connect(XIAOAI_IP, XIAOAI_PORT)) {
        client.print(header);
        client.print(soapBody);
        delay(500);
        String playBody = "<?xml version=\"1.0\"?>"
            "<s:Envelope xmlns:s=\"http://schemas.xmlsoap.org/soap/envelope/\">"
            "<s:Body>"
            "<u:Play xmlns:u=\"urn:schemas-upnp-org:service:AVTransport:1\">"
            "<InstanceID>0</InstanceID><Speed>1</Speed>"
            "</u:Play></s:Body></s:Envelope>";
        String playHeader = "POST /upnp/control/AVTransport HTTP/1.1\r\n";
        playHeader += "Host: " + String(XIAOAI_IP) + ":" + String(XIAOAI_PORT) + "\r\n";
        playHeader += "Content-Type: text/xml; charset=\"utf-8\"\r\n";
        playHeader += "SOAPAction: \"urn:schemas-upnp-org:service:AVTransport:1#Play\"\r\n";
        playHeader += "Content-Length: " + String(playBody.length()) + "\r\n\r\n";
        client.print(playHeader);
        client.print(playBody);
        Serial.println("XiaoAi play OK");
    } else {
        Serial.println("XiaoAi connect fail");
    }
    client.stop();
}

void playOnXiaoAi(String songName) {
    setAgentState(PLAYING_MUSIC);
    uiUpdateState(String(i18n_playing_music()) + ": " + songName);
    speakBluey(String(i18n_ok_play()) + " " + songName);

    String searchUrl = "http://your-music-api.com/search?song=" + urlEncode(songName);
    HTTPClient http;
    http.begin(searchUrl);
    int code = http.GET();
    if (code == 200) {
        String response = http.getString();
        DynamicJsonDocument doc(1024);
        deserializeJson(doc, response);
        String musicUrl = doc["url"].as<String>();
        sendDLNACommand(musicUrl);
        uiShowMusicControl(songName.c_str());
    } else {
        speakBluey(String(i18n_cant_find_song()));
        setAgentState(IDLE);
    }
    http.end();
}
