#pragma once

void createTasks();

void sensorTask(void* pvParameters);
void lcdTask(void* pvParameters);
void serialTask(void* pvParameters);
void buzzerTask(void* pvParameters);
