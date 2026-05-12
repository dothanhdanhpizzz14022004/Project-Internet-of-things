#include "task_webserver.h"
#include "global.h"
#include <WiFi.h>
#include <LittleFS.h>

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

bool webserver_isrunning = false;

// ====================== GỬI DỮ LIỆU REALTIME ======================
void Webserver_sendata(String data)
{
    if (ws.count() > 0) {
        ws.textAll(data);
    }
}

// ====================== XỬ LÝ WEBSOCKET ======================
void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len)
{
    if (type == WS_EVT_CONNECT) {
        Serial.printf("WebSocket client #%u connected\n", client->id());
        // Gửi trạng thái ngay khi client kết nối
        String json = "{\"led1\":" + String(led1_state) + ",\"led2\":" + String(led2_state) +
                      ",\"temp\":" + String(glob_temperature) + ",\"humi\":" + String(glob_humidity) + "}";
        client->text(json);
    }
}

// ====================== KHỞI TẠO SERVER ======================
void connnectWSV()
{
    // === KHỞI TẠO ACCESS POINT ===
    WiFi.mode(WIFI_AP);
    WiFi.softAP("ESP32-IoT-Nhom10", "12345678");   // Có thể đổi tên

    Serial.print("AP IP Address: ");
    Serial.println(WiFi.softAPIP());

    // === WEBSOCKET ===
    ws.onEvent(onEvent);
    server.addHandler(&ws);

    // === SERVE FILE TỪ LITTLEFS ===
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/index.html", "text/html");
    });
    server.on("/styles.css", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/styles.css", "text/css");
    });
    server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/script.js", "application/javascript");
    });

    // === ĐIỀU KHIỂN 2 THIẾT BỊ ===
    server.on("/led1/on", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED1_PIN, HIGH);
        led1_state = true;
        Webserver_sendata("{\"led1\":true}");
        request->send(200, "text/plain", "LED1 ON");
    });

    server.on("/led1/off", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED1_PIN, LOW);
        led1_state = false;
        Webserver_sendata("{\"led1\":false}");
        request->send(200, "text/plain", "LED1 OFF");
    });

    server.on("/led2/on", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED2_PIN, HIGH);
        led2_state = true;
        Webserver_sendata("{\"led2\":true}");
        request->send(200, "text/plain", "LED2 ON");
    });

    server.on("/led2/off", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED2_PIN, LOW);
        led2_state = false;
        Webserver_sendata("{\"led2\":false}");
        request->send(200, "text/plain", "LED2 OFF");
    });

    // === TRẢ VỀ TRẠNG THÁI ===
    server.on("/status", HTTP_GET, [](AsyncWebServerRequest *request){
        String json = "{";
        json += "\"led1\":" + String(led1_state ? "true" : "false") + ",";
        json += "\"led2\":" + String(led2_state ? "true" : "false") + ",";
        json += "\"temp\":" + String(glob_temperature) + ",";
        json += "\"humi\":" + String(glob_humidity);
        json += "}";
        request->send(200, "application/json", json);
    });

    server.begin();
    ElegantOTA.begin(&server);
    webserver_isrunning = true;

    Serial.println("🌐 Async Web Server + AP Mode Started Successfully!");
}

void Webserver_stop()
{
    ws.closeAll();
    server.end();
    webserver_isrunning = false;
}

void Webserver_reconnect()
{
    if (!webserver_isrunning) {
        connnectWSV();
    }
    ElegantOTA.loop();
}