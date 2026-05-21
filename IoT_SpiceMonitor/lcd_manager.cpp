#include "lcd_manager.h"
#include "globals.h"

void initializeLCD() {

  lcdMutex = xSemaphoreCreateMutex();

  Wire.begin(21, 22);

  Wire.setClock(100000);

  int status = lcd.begin(16, 2);

  if (status) {

    Serial.print("LCD Init Failed: ");
    Serial.println(status);

    // while (1);
  }

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Kitchen Spice");

  lcd.setCursor(0, 1);
  lcd.print("Monitor Ready");

  delay(2000);
}

void updateLCD() {

  static uint8_t currentBox = 0;

  if (xSemaphoreTake(
        lcdMutex,
        pdMS_TO_TICKS(200)
      ) == pdTRUE) {

    lcd.clear();

    lcd.setCursor(0, 0);

    lcd.print("B");
    lcd.print(currentBox + 1);
    lcd.print(":");

    String name =
      containers[currentBox].name;

    if (name.length() > 12) {
      name = name.substring(0, 12);
    }

    lcd.print(name);

    lcd.setCursor(0, 1);

    lcd.print(
      (int)containers[currentBox].filteredWeight
    );

    lcd.print("g ");

    if (containers[currentBox].lidOpen) {
      lcd.print("OPEN");
    }
    else {
      lcd.print("CLOSE");
    }

    xSemaphoreGive(lcdMutex);
  }

  currentBox++;

  if (currentBox >= TOTAL_CONTAINERS) {
    currentBox = 0;
  }
}

void printOnLCD(const char *line1, const char *line2)
{
    lcd.clear();

    lcd.setCursor(0, 0);
    lcd.print(line1);

    lcd.setCursor(0, 1);
    lcd.print(line2);
}