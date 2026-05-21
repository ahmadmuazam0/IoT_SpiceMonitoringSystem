#include "globals.h"

#include "sensor_manager.h"
#include "lcd_manager.h"
#include "buzzer.h"
#include "web_server.h"
#include "tasks.h"

void setup() {

  Serial.begin(115200);

  initializeLCD();

  initializeBuzzer();

  initializeContainers();

  initializeSensors();

  startHotspot();

  setupWebServer();

  createTasks();

  Serial.println("System Ready");
}

void loop() {
  vTaskDelay(1000 / portTICK_PERIOD_MS);
}
