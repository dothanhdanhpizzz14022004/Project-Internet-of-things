#include "task_webserver.h"
#include "global.h"

AsyncWebServer server(80);
AsyncWebSocket ws("/ws");

bool webserver_isrunning = false;

void Webserver_sendata(String data)
{
    if (ws.count() > 0)
    {
        ws.textAll(data); // Gửi đến tất cả client đang kết nối
        Serial.println("📤 Đã gửi dữ liệu qua WebSocket: " + data);
    }
    else
    {
        Serial.println("⚠️ Không có client WebSocket nào đang kết nối!");
    }
}

void onEvent(AsyncWebSocket *server, AsyncWebSocketClient *client, AwsEventType type, void *arg, uint8_t *data, size_t len)
{
    if (type == WS_EVT_CONNECT)
    {
        Serial.printf("WebSocket client #%u connected from %s\n", client->id(), client->remoteIP().toString().c_str());
    }
    else if (type == WS_EVT_DISCONNECT)
    {
        Serial.printf("WebSocket client #%u disconnected\n", client->id());
    }
    else if (type == WS_EVT_DATA)
    {
        AwsFrameInfo *info = (AwsFrameInfo *)arg;

        if (info->opcode == WS_TEXT)
        {
            String message;
            message += String((char *)data).substring(0, len);
            // parseJson(message, true);
            handleWebSocketMessage(message);
        }
    }
}

void connnectWSV()
{
    ws.onEvent(onEvent);
    server.addHandler(&ws);

    // Serve static files
    server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/index.html", "text/html");
    });
    server.on("/styles.css", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/styles.css", "text/css");
    });
    server.on("/script.js", HTTP_GET, [](AsyncWebServerRequest *request){
        request->send(LittleFS, "/script.js", "application/javascript");
    });

    // ================== ĐIỀU KHIỂN 2 THIẾT BỊ ==================
    // LED1
    server.on("/led1/on", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED1_PIN, HIGH);
        led1_state = true;
        request->send(200, "text/plain", "LED1 ON");
    });

    server.on("/led1/off", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED1_PIN, LOW);
        led1_state = false;
        request->send(200, "text/plain", "LED1 OFF");
    });

    // LED2
    server.on("/led2/on", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED2_PIN, HIGH);
        led2_state = true;
        request->send(200, "text/plain", "LED2 ON");
    });

    server.on("/led2/off", HTTP_GET, [](AsyncWebServerRequest *request){
        digitalWrite(LED2_PIN, LOW);
        led2_state = false;
        request->send(200, "text/plain", "LED2 OFF");
    });

    // Trả về trạng thái JSON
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

    Serial.println("Web Server started in AP Mode");
}

void Webserver_stop()
{
    ws.closeAll();
    server.end();
    webserver_isrunning = false;
}

void Webserver_reconnect()
{
    if (!webserver_isrunning)
    {
        connnectWSV();
    }
    ElegantOTA.loop();
}
