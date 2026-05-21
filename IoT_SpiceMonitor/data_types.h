#pragma once

struct SpiceContainer {

  String name;

  float rawWeight;
  float filteredWeight;

  float tareOffset;

  float calibrationFactor;

  float lowThreshold;
  float emptyThreshold;

  bool lidOpen;

  bool alarmEnabled;

  bool lowStock;
  bool emptyStock;
};

enum BuzzerMode {
  BUZZER_IDLE,
  BUZZER_LOW_STOCK,
  BUZZER_EMPTY_STOCK
};
