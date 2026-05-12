#include "neo_blinky.h"

extern float glob_humidity; 
extern SemaphoreHandle_t xSemaphoreHumidityUpdate;

void neo_blinky(void *pvParameters){
    Adafruit_NeoPixel strip(LED_COUNT, NEO_PIN, NEO_GRB + NEO_KHZ800);
    strip.begin();
    strip.show();

    while(1) {
        if (xSemaphoreTake(xSemaphoreHumidityUpdate, portMAX_DELAY) == pdTRUE) {
            
            if (glob_humidity < 40.0) {
                strip.setPixelColor(0, strip.Color(255, 255, 0)); //Yellow
            } 
            else if (glob_humidity >= 40.0 && glob_humidity <= 70.0) {
                strip.setPixelColor(0, strip.Color(0, 255, 0));   //Green
            } 
            else {
                strip.setPixelColor(0, strip.Color(255, 0, 0));   //Red
            }
            strip.show();
        }
    }
}