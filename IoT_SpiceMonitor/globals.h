#pragma once

#include <WiFi.h>
#include <ESPAsyncWebServer.h>
#include <AsyncTCP.h>
#include <HX711_ADC.h>
#include <ArduinoJson.h>

#include <Wire.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

#include "config.h"
#include "pins.h"
#include "data_types.h"

extern AsyncWebServer server;

extern hd44780_I2Cexp lcd;

extern SemaphoreHandle_t lcdMutex;

extern SpiceContainer containers[TOTAL_CONTAINERS];

extern HX711_ADC scale1;
extern HX711_ADC scale2;
extern HX711_ADC scale3;
extern HX711_ADC scale4;
extern HX711_ADC scale5;

extern HX711_ADC* scales[TOTAL_CONTAINERS];

extern const uint8_t irPins[TOTAL_CONTAINERS];

extern BuzzerMode buzzerMode;

extern String defaultNames[TOTAL_CONTAINERS];
