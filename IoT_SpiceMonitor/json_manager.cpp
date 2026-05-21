#include "json_manager.h"
#include "globals.h"

String generateJSON() {

  DynamicJsonDocument doc(4096);

  JsonArray arr = doc.to<JsonArray>();

  for (int i = 0; i < TOTAL_CONTAINERS; i++) {

    JsonObject obj = arr.createNestedObject();

    obj["name"] = containers[i].name;

    obj["weight"] =
      round(containers[i].filteredWeight * 10.0) / 10.0;

    obj["threshold"] =
      containers[i].lowThreshold;

    obj["emptyThreshold"] =
      containers[i].emptyThreshold;

    obj["lid"] =
      containers[i].lidOpen;

    obj["low"] =
      containers[i].lowStock;

    obj["empty"] =
      containers[i].emptyStock;

    obj["alarmEnabled"] =
      containers[i].alarmEnabled;
  }

  String output;

  serializeJson(doc, output);

  return output;
}
