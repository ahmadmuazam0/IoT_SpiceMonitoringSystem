#include "sensor_manager.h"
#include "globals.h"

void initializeContainers() {

  for (int i = 0; i < TOTAL_CONTAINERS; i++) {

    containers[i].name = defaultNames[i];

    containers[i].rawWeight = 0;
    containers[i].filteredWeight = 0;

    containers[i].tareOffset = 0;

    containers[i].calibrationFactor = -420.0;

    containers[i].lowThreshold = 200;
    containers[i].emptyThreshold = 20;

    containers[i].lidOpen = false;

    containers[i].alarmEnabled = true;

    containers[i].lowStock = false;
    containers[i].emptyStock = false;
  }
}

void initializeSensors() {

  for (int i = 0; i < TOTAL_CONTAINERS; i++) {

    pinMode(irPins[i], INPUT);

    scales[i]->begin();

    scales[i]->start(2000);

    scales[i]->setCalFactor(
      containers[i].calibrationFactor
    );

    Serial.print("HX711 Initialized: ");
    Serial.println(i + 1);
  }
}

void updateSensors() {

  for (int i = 0; i < TOTAL_CONTAINERS; i++) {

    scales[i]->update();

    float weight =
      scales[i]->getData() * -1.0;

    weight -= containers[i].tareOffset;

    if (weight < 0) {
      weight = 0;
    }

    containers[i].rawWeight = weight;

    containers[i].filteredWeight =
      (containers[i].filteredWeight * 0.8f) +
      (weight * 0.2f);

    if (containers[i].filteredWeight < 1.0f) {
      containers[i].filteredWeight = 0;
    }

    containers[i].lidOpen =
      digitalRead(irPins[i]);

    containers[i].lowStock =
      containers[i].filteredWeight <=
      containers[i].lowThreshold;

    containers[i].emptyStock =
      containers[i].filteredWeight <=
      containers[i].emptyThreshold;
  }

  checkAlarmConditions();
}

void checkAlarmConditions() {

  bool emptyFound = false;
  bool lowFound = false;

  for (int i = 0; i < TOTAL_CONTAINERS; i++) {

    if (!containers[i].alarmEnabled)
      continue;

    if (containers[i].emptyStock) {
      emptyFound = true;
    }
    else if (containers[i].lowStock) {
      lowFound = true;
    }
  }

  if (emptyFound) {
    buzzerMode = BUZZER_EMPTY_STOCK;
  }
  else if (lowFound) {
    buzzerMode = BUZZER_LOW_STOCK;
  }
  else {
    buzzerMode = BUZZER_IDLE;
  }
}
