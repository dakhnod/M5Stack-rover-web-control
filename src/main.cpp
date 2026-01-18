#include <Arduino.h>
#include <Wire.h>
#include <LittleFS.h>
#include <AsyncTCP.h>
#include <WiFi.h>
#include <ESPAsyncWebServer.h> 

AsyncWebServer server(80);
AsyncWebSocket webSocket("/ws");

void setup() {
    pinMode(4, OUTPUT);
    digitalWrite(4, HIGH);

    Serial.begin(115200);

    Wire.begin(0, 26);

    WiFi.onEvent([](arduino_event_id_t event){
        Serial.println(WiFi.localIP());
    }, ARDUINO_EVENT_WIFI_STA_GOT_IP);

    WiFi.begin();

    if(!LittleFS.begin()) {
        Serial.println("failed opening littlefs");
        delay(999999);
    }
    server.serveStatic("/static", LittleFS, "/");

    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->redirect("/static/index.html");
    });   

    server.addHandler(&webSocket);
    server.begin();

    webSocket.onEvent([](AsyncWebSocket* server, AsyncWebSocketClient* client, AwsEventType type, void* arg, uint8_t* data, size_t len) {
        if(type == WS_EVT_CONNECT) {
            Serial.println("WS connected");
            return;
        }

        if(type != WS_EVT_DATA) {
            return;
        }


        char nullTerminated[len + 1];

        memcpy(nullTerminated, data, len);
        nullTerminated[len] = 0;

        char *token = strtok(nullTerminated, ",");
        uint8_t reg = 0;

        Wire.beginTransmission(0x38);
        Wire.write(0x00);

        // extract comma-seperated values
        while(token) {
            uint8_t value = atoi(token);
            Serial.printf("Writing value %d\n", value);
            Wire.write(value);

            token = strtok(NULL, ",");
        }

        Wire.endTransmission();
    });
}

void loop() {
}