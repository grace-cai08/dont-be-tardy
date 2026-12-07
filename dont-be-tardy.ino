#include <ESP32Servo.h>
#include <TFT_eSPI.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>

#define PIN_SG90 27

#define PWM_FREQ_HZ 50
#define PULSE_MIN_US 500
#define PULSE_MAX_US 2400

const char* ssid = //enter WiFi network name
const unsigned long POLL_INTERVAL_MS = 30000;
unsigned long lastPoll = 0;
int stepDelayMs = 0;
int pos = 90, dir = 1;
unsigned long lastStep = 0;

Servo servo;
TFT_eSPI tft = TFT_eSPI();

void setup() {
  Serial.begin(115200);

  //setup initial display
  tft.init();
  tft.setRotation(2);
  tft.fillScreen(TFT_BLACK);

  servo.setPeriodHertz(PWM_FREQ_HZ);
  servo.attach(PIN_SG90, PULSE_MIN_US, PULSE_MAX_US);
  servo.write(pos);

  WiFi.begin(ssid);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.print("Connected to WiFi");

  if (WiFi.status() == WL_CONNECTED) {
    fetchNextBus();
  } else {
    Serial.println("WiFi not connected");
  }

}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    WiFi.reconnect();
    delay(2000);
    return;
  }
  if (millis() - lastPoll >= POLL_INTERVAL_MS) {
    lastPoll = millis();
    fetchNextBus();
  }
  updateSweep();
}

void fetchNextBus() {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;

  String url = "https://bustime-classic.mta.info/api/siri/stop-monitoring.json";
  //specifying parameters
  url += //add key here
  url += "&version=2"; //version suggested by MTA developer website
  url += "&MonitoringRef=400595"; //stop code for 110/Columbus stop
  url += "&DirectionRef=0"; //direction: northbound

  if (!http.begin(client, url)) {
    Serial.println("http.begin failed");
    return;
  }

  int code = http.GET();
  if (code != HTTP_CODE_OK) {
    Serial.printf("HTTP error: %d\n", code);;
    http.end();
    return;
  }

  String body = http.getString();
  http.end();

  JSONVar doc = JSON.parse(body);
  if (JSON.typeof(doc) == "undefined") {
    Serial.println("JSON parse failed");
    return;
  }
  
  JSONVar visits = doc["Siri"]["ServiceDelivery"]["StopMonitoringDelivery"][0]["MonitoredStopVisit"];

  int stops = -1;
  if (JSON.typeof(visits) == "array" && visits.length() > 0) {
    JSONVar call = visits[0]["MonitoredVehicleJourney"]["MonitoredCall"];
    if (call.hasOwnProperty("NumberOfStopsAway")) {
      stops = (int)call["NumberOfStopsAway"];
    }
  }

  Serial.printf("Next M4: %d stops away\n", stops);
  setSpeed(stops);

  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(3);
  tft.setCursor(10, 10);
  if (stops < 0) tft.print("No M4");
  else tft.printf("M4:%d\nstops\naway", stops);
  tft.println();
  tft.println();
  
  if ((stops <= 2) && (stops >= 0)) {
    tft.setTextColor(TFT_RED);
    tft.println("HURRY!");
    tft.setTextColor(TFT_WHITE);
  } else if (stops <= 5) {
    tft.setTextColor(TFT_ORANGE);
    tft.println("Get a\nmove on\n...");
    tft.setTextColor(TFT_WHITE);
  } else if (stops <= 10) {
    tft.setTextColor(TFT_GREENYELLOW);
    tft.println("Start\npacking\nsoon");
    tft.setTextColor(TFT_WHITE);
  } else if (stops <= 20) {
    tft.setTextColor(TFT_MAGENTA);
    tft.println("On its\nway for\nsure");
    tft.setTextColor(TFT_WHITE);
  } else {
    tft.setTextColor(TFT_CYAN);
    tft.println("relax...");
    tft.setTextColor(TFT_WHITE);
  }
}

void setSpeed(int stops) {
  if (stops < 0) { stepDelayMs = 0; } //stop if there is no bus coming
  else if (stops <= 2) { stepDelayMs = 3; } //one stop away
  else if (stops <= 5) { stepDelayMs = 5; } //5 stops away
  else if (stops <= 10) { stepDelayMs = 10; } //5-10 stops away
  else if (stops <= 20) { stepDelayMs = 15; } //10-20 stops away
  else { stepDelayMs = 30; } //over 20 stops
}

void updateSweep() { //rotates servo
  if (stepDelayMs == 0) return;
  unsigned long now = millis();
  unsigned long elapsed = now - lastStep;
  if (elapsed < 20) return;

  int steps = elapsed / stepDelayMs;
  if (steps == 0) return;
  if (steps > 90) { lastStep = now; return; }  // skip big gaps, e.g. after fetchNextBus()
  lastStep += (unsigned long)steps * stepDelayMs;

  pos += dir * steps;
  if (pos >= 180) { pos = 180; dir = -1; }
  if (pos <= 0)   { pos = 0;   dir = 1; }
  servo.write(pos);
}



