#include "globals.h"

AsyncWebServer server(80);

hd44780_I2Cexp lcd;

SemaphoreHandle_t lcdMutex;

HX711_ADC scale1(HX1_DT, HX711_SCK_PIN);
HX711_ADC scale2(HX2_DT, HX711_SCK_PIN);
HX711_ADC scale3(HX3_DT, HX711_SCK_PIN);
HX711_ADC scale4(HX4_DT, HX711_SCK_PIN);
HX711_ADC scale5(HX5_DT, HX711_SCK_PIN);

HX711_ADC* scales[TOTAL_CONTAINERS] = {
  &scale1,
  &scale2,
  &scale3,
  &scale4,
  &scale5
};

const uint8_t irPins[TOTAL_CONTAINERS] = {
  IR1_PIN,
  IR2_PIN,
  IR3_PIN,
  IR4_PIN,
  IR5_PIN
};

SpiceContainer containers[TOTAL_CONTAINERS];

String defaultNames[TOTAL_CONTAINERS] = {
  "Salt",
  "Chili",
  "Turmeric",
  "Pepper",
  "Coriander"
};

BuzzerMode buzzerMode = BUZZER_IDLE;
