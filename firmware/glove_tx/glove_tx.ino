#include <WiFi.h>
#include <HTTPClient.h>

// Connects to the ESP8266 SoftAP hosted on the robotic arm
const char* ssid = "ESP8266_Server";
const char* password = "12345678";

const char* serverIP = "192.168.4.1";
const int serverPort = 80;

// 5 flex sensor analog inputs on ESP32 (ADC1 + GPIO25)
const int flexpin1 = 34;
const int flexpin2 = 35;
const int flexpin3 = 32;
const int flexpin4 = 33;
const int flexpin5 = 25;

int flexval1, flexval2, flexval3, flexval4, flexval5;
int servopos1, servopos2, servopos3, servopos4, servopos5;

void setup() {
  Serial.begin(9600);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to Wi-Fi");
}

void loop() {
  // Read and map each sensor's calibrated ADC range to servo angles (10 - 180 deg)
  flexval1 = analogRead(flexpin1);
  servopos1 = constrain(map(flexval1, 1300, 1800, 180, 0), 10, 180);

  flexval2 = analogRead(flexpin2);
  servopos2 = constrain(map(flexval2, 1100, 1500, 180, 0), 10, 180);

  flexval3 = analogRead(flexpin3);
  servopos3 = constrain(map(flexval3, 750, 1250, 180, 0), 10, 180);

  flexval4 = analogRead(flexpin4);
  servopos4 = constrain(map(flexval4, 100, 300, 180, 0), 10, 180);

  flexval5 = analogRead(flexpin5);
  servopos5 = constrain(map(flexval5, 1450, 1670, 180, 0), 10, 180);

  String jsonData = String("{\"servopos1\":") + servopos1 +
                    ",\"servopos2\":" + servopos2 +
                    ",\"servopos3\":" + servopos3 +
                    ",\"servopos4\":" + servopos4 +
                    ",\"servopos5\":" + servopos5 + "}";

  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    String url = String("http://") + serverIP + ":" + serverPort + "/data";
    http.begin(url);
    http.addHeader("Content-Type", "application/json");
    int httpResponseCode = http.POST(jsonData);
    http.end();
  }
  delay(1000);
}
