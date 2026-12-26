
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

// ================= WIFI =================
const char* SSID = "Medina";
const char* PASS = "satuduatiga#";

// ================= SERVER =================
const char* URL = "http://192.168.0.102:3000/api/sensor-data";

// ================= SENSOR =================
const int PIN = A0;
const int KERING = 676;
const int BASAH = 446;

// ================= DEVICE =================
const char* DEVICE_ID = "ESP8266-001";

WiFiClient client;
HTTPClient http;

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  Serial.println();
  Serial.println("SMART SOIL MONITORING");

  WiFi.begin(SSID, PASS);

  Serial.print("Menghubungkan WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi terhubung!");
  Serial.print("IP ESP8266: ");
  Serial.println(WiFi.localIP());
}

// ================= LOOP =================
void loop() {

  // Membaca sensor
  int sensorValue = analogRead(PIN);

  // Menghitung kelembapan
  float moisture = ((float)(KERING - sensorValue) /
                    (KERING - BASAH)) * 100.0;

  moisture = constrain(moisture, 0, 100);

  // Menentukan status
  String status;

  if (moisture < 40) {
    status = "Kering";
  } 
  else if (moisture < 70) {
    status = "Normal";
  } 
  else {
    status = "Basah";
  }

  // Menampilkan data
  Serial.println("----------------------");
  Serial.print("Nilai Sensor: ");
  Serial.println(sensorValue);

  Serial.print("Kelembapan: ");
  Serial.print(moisture);
  Serial.println("%");

  Serial.print("Status: ");
  Serial.println(status);

  // Memastikan WiFi terhubung
  if (WiFi.status() == WL_CONNECTED) {

    http.begin(client, URL);
    http.addHeader("Content-Type", "application/json");

    // Membuat JSON
    String json = "{";
    json += "\"device_id\":\"" + String(DEVICE_ID) + "\",";
    json += "\"sensor_value\":" + String(sensorValue) + ",";
    json += "\"moisture\":" + String(moisture, 2);
    json += "}";

    // Mengirim data ke server
    int httpCode = http.POST(json);

    Serial.print("HTTP Response: ");
    Serial.println(httpCode);

    if (httpCode > 0) {
      Serial.println(http.getString());
    } 
    else {
      Serial.println("Gagal mengirim data!");
      Serial.println(http.errorToString(httpCode));
    }

    http.end();

  } 
  else {
    Serial.println("WiFi terputus!");
    WiFi.reconnect();
  }

  delay(5000);
}
