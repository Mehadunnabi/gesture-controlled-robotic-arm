#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <Servo.h>

const char* ssid = "ESP8266_Server";
const char* password = "12345678";

ESP8266WebServer server(80);

Servo servo1, servo2, servo3, servo4, servo5;

const int servoPin1 = D0;
const int servoPin2 = D2;
const int servoPin3 = D3;
const int servoPin4 = D4;
const int servoPin5 = D5;

int servopos1, servopos2, servopos3, servopos4, servopos5;

int getValueFromJSON(const String& json, const String& key) {
  String pattern = "\"" + key + "\":";
  int idx = json.indexOf(pattern);
  if (idx == -1) return 10;

  int start = idx + pattern.length();
  int end = json.indexOf(',', start);
  if (end == -1) {
    end = json.indexOf('}', start);
  }
  if (end == -1) return 10;

  return constrain(json.substring(start, end).toInt(), 10, 180);
}

void handleData() {
  if (server.hasArg("plain")) {
    String body = server.arg("plain");
    servopos1 = getValueFromJSON(body, "servopos1");
    servopos2 = getValueFromJSON(body, "servopos2");
    servopos3 = getValueFromJSON(body, "servopos3");
    servopos4 = getValueFromJSON(body, "servopos4");
    servopos5 = getValueFromJSON(body, "servopos5");

    servo1.write(servopos1);
    servo2.write(servopos2);
    servo3.write(servopos3);
    servo4.write(servopos4);
    servo5.write(servopos5);

    server.send(200, "text/plain", "Data received");
  } else {
    server.send(400, "text/plain", "Invalid request");
  }
}

void setup() {
  Serial.begin(9600);
  servo1.attach(servoPin1);
  servo2.attach(servoPin2);
  servo3.attach(servoPin3);
  servo4.attach(servoPin4);
  servo5.attach(servoPin5);

  // Start Wi-Fi Soft Access Point (default IP: 192.168.4.1)
  WiFi.softAP(ssid, password);
  server.on("/data", HTTP_POST, handleData);
  server.begin();
}

void loop() {
  server.handleClient();
}
