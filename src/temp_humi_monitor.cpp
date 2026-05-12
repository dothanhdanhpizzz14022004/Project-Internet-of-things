#include "temp_humi_monitor.h"
DHT20 dht20;
LiquidCrystal_I2C lcd(33,16,2);


void temp_humi_monitor(void *pvParameters){

    Wire.begin(11, 12);
    Serial.begin(115200);
    dht20.begin();

    while (1){
        // Đọc dữ liệu từ cảm biến DHT20
        dht20.read();
        
        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        // Kiểm tra lỗi đọc cảm biến
        if (isnan(temperature) || isnan(humidity)) {
            Serial.println("Failed to read from DHT sensor!");
        } else {
            // 1. Cập nhật vào biến toàn cục
            glob_temperature = temperature;
            glob_humidity = humidity;

            // 2. GIẢI PHÓNG SEMAPHORE (GIVE)
            // Gửi tín hiệu để báo cho task LED rằng đã có dữ liệu độ ẩm mới
            if (xSemaphoreHumidityUpdate != NULL) {
                xSemaphoreGive(xSemaphoreHumidityUpdate);
            }

            // In ra Serial để kiểm tra
            Serial.printf("Humidity: %.2f%% | Temp: %.2f°C - [Signal Sent]\n", humidity, temperature);
        }

        // Đợi 5 giây cho lần đọc tiếp theo
        vTaskDelay(pdMS_TO_TICKS(5000));
    }
    
}