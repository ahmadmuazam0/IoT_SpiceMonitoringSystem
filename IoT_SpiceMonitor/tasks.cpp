#include "tasks.h"
#include "globals.h"

#include "sensor_manager.h"
#include "lcd_manager.h"
#include "buzzer.h"

TaskHandle_t sensorTaskHandle;
TaskHandle_t lcdTaskHandle;
TaskHandle_t serialTaskHandle;
TaskHandle_t buzzerTaskHandle;

void sensorTask(void* pvParameters) {

  while (1) {

    updateSensors();

    vTaskDelay(
      SENSOR_UPDATE_INTERVAL /
      portTICK_PERIOD_MS
    );
  }
}

void lcdTask(void* pvParameters) {

  while (1) {

    updateLCD();

    vTaskDelay(
      LCD_UPDATE_INTERVAL /
      portTICK_PERIOD_MS
    );
  }
}

void serialTask(void* pvParameters) {

  while (1) {

    Serial.println("====================");

    for (int i = 0; i < TOTAL_CONTAINERS; i++) {

      Serial.print("Container: ");
      Serial.println(containers[i].name);

      Serial.print("Weight: ");
      Serial.println(containers[i].filteredWeight);

      Serial.print("Lid: ");
      Serial.println(containers[i].lidOpen);

      Serial.println("------------------");
    }

    vTaskDelay(
      SERIAL_UPDATE_INTERVAL /
      portTICK_PERIOD_MS
    );
  }
}

void buzzerTask(void* pvParameters) {

  while (1) {
    processBuzzer();
  }
}

void createTasks() {

  xTaskCreatePinnedToCore(
    sensorTask,
    "SensorTask",
    6000,
    NULL,
    2,
    &sensorTaskHandle,
    1
  );

  xTaskCreatePinnedToCore(
    lcdTask,
    "LCDTask",
    4000,
    NULL,
    1,
    &lcdTaskHandle,
    1
  );

  xTaskCreatePinnedToCore(
    serialTask,
    "SerialTask",
    5000,
    NULL,
    1,
    &serialTaskHandle,
    0
  );

  xTaskCreatePinnedToCore(
    buzzerTask,
    "BuzzerTask",
    3000,
    NULL,
    1,
    &buzzerTaskHandle,
    1
  );
}
