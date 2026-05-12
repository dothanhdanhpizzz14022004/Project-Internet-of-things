#include "temp_humi_monitor.h"
DHT20 dht20;
LiquidCrystal_I2C lcd(33,16,2);


void temp_humi_monitor(void *pvParameters){
    // Khởi tạo 1 lần duy nhất
    Wire.begin(11, 12);
    dht20.begin();

    while (1){
        dht20.read();
        float temperature = dht20.getTemperature();
        float humidity = dht20.getHumidity();

        if (!isnan(temperature) && !isnan(humidity)) {
            glob_temperature = temperature;
            glob_humidity = humidity;

            if (xSemaphoreHumidityUpdate != NULL) {
                xSemaphoreGive(xSemaphoreHumidityUpdate);
            }
            Serial.printf("Humidity: %.2f%% | Temp: %.2f°C\n", humidity, temperature);
        }

        vTaskDelay(pdMS_TO_TICKS(5000));
    }
}