#include "buzzer.h"
#include "globals.h"

void initializeBuzzer() {
  pinMode(BUZZER_PIN, OUTPUT);
}

void beep(uint16_t duration) {

  digitalWrite(BUZZER_PIN, HIGH);

  vTaskDelay(duration / portTICK_PERIOD_MS);

  digitalWrite(BUZZER_PIN, LOW);
}

void processBuzzer() {

  switch (buzzerMode) {

    case BUZZER_LOW_STOCK:

      digitalWrite(BUZZER_PIN, HIGH);
      vTaskDelay(500 / portTICK_PERIOD_MS);

      digitalWrite(BUZZER_PIN, LOW);
      vTaskDelay(1000 / portTICK_PERIOD_MS);

    break;

    case BUZZER_EMPTY_STOCK:

      digitalWrite(BUZZER_PIN, HIGH);
      vTaskDelay(500 / portTICK_PERIOD_MS);

      digitalWrite(BUZZER_PIN, LOW);
      vTaskDelay(200 / portTICK_PERIOD_MS);

    break;

    default:

      digitalWrite(BUZZER_PIN, LOW);
      vTaskDelay(300 / portTICK_PERIOD_MS);

    break;
  }
}
