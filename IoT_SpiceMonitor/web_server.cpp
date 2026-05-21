#include "web_server.h"
#include "globals.h"
#include "json_manager.h"
#include "html_page.h"
#include "lcd_manager.h"

void startHotspot() {

  WiFi.mode(WIFI_AP);

  bool apStarted = WiFi.softAP(
    HOTSPOT_SSID,
    HOTSPOT_PASSWORD
  );

  if (apStarted) {

    Serial.println("Hotspot Started");
    IPAddress IP = WiFi.softAPIP();

    Serial.println(IP);

    // Convert IP to string
    String ipStr = IP.toString();

    printOnLCD(HOTSPOT_SSID, ipStr.c_str());
  }
}

void setupWebServer() {

  server.on("/", HTTP_GET,
  [](AsyncWebServerRequest *request) {

    request->send_P(
      200,
      "text/html",
      index_html
    );
  });

  server.on("/data", HTTP_GET,
  [](AsyncWebServerRequest *request) {

    request->send(
      200,
      "application/json",
      generateJSON()
    );
  });

  server.on("/tare", HTTP_GET,
  [](AsyncWebServerRequest *request) {

    int id =
      request->getParam("id")
      ->value().toInt();

    containers[id].tareOffset =
      containers[id].filteredWeight;

    Serial.print("Tare Done: ");
    Serial.println(containers[id].name);

    request->send(200, "text/plain", "OK");
  });

  server.on("/toggle", HTTP_GET,
  [](AsyncWebServerRequest *request) {

    int id =
      request->getParam("id")
      ->value().toInt();

    containers[id].alarmEnabled =
      !containers[id].alarmEnabled;

    request->send(200, "text/plain", "OK");
  });

  server.on("/threshold", HTTP_GET,
  [](AsyncWebServerRequest *request) {

    int id =
      request->getParam("id")
      ->value().toInt();

    float low =
      request->getParam("value")
      ->value().toFloat();

    float empty =
      request->getParam("empty")
      ->value().toFloat();

    containers[id].lowThreshold = low;
    containers[id].emptyThreshold = empty;

    request->send(200, "text/plain", "OK");
  });

  server.begin();
}
