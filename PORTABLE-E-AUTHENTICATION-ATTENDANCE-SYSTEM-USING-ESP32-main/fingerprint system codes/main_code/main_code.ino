#include <Adafruit_Fingerprint.h>
#include <WiFi.h>
#include <Wire.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <RTClib.h>
#include <SoftwareSerial.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>

// ---------------- WIFI & FIREBASE ----------------
#define WIFI_SSID "abcd"
#define WIFI_PASSWORD "12345678"

#define FIREBASE_HOST "https://your-project-id.firebaseio.com"
#define FIREBASE_AUTH "YOUR_DATABASE_SECRET"

// ---------------- FINGERPRINT ----------------
#define RX_PIN 16
#define TX_PIN 17

SoftwareSerial mySerial(RX_PIN, TX_PIN);
Adafruit_Fingerprint finger(&mySerial);

// ---------------- RTC & LCD ----------------
RTC_DS3231 rtc;
hd44780_I2Cexp lcd;
WiFiClientSecure client;
HTTPClient http;

// ---------------- SETUP WIFI ----------------
void setupWiFi() {
  lcd.clear();
  lcd.print("Connecting WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    lcd.setCursor(0, 1);
    lcd.print(".");
  }

  client.setInsecure();
  lcd.clear();
  lcd.print("WiFi Connected");
  delay(1500);
}

// ---------------- PERIOD LOGIC ----------------
String getPeriod(int hour) {
  if (hour >= 9 && hour < 10) return "Period-1";
  if (hour >= 10 && hour < 11) return "Period-2";
  if (hour >= 11 && hour < 12) return "Period-3";
  if (hour >= 14 && hour < 15) return "Period-4";
  return "No-Class";
}

// ---------------- FINGERPRINT MATCH ----------------
int getFingerprintID() {
  if (finger.getImage() != FINGERPRINT_OK) return -1;
  if (finger.image2Tz() != FINGERPRINT_OK) return -1;
  if (finger.fingerFastSearch() != FINGERPRINT_OK) return -1;
  return finger.fingerID;
}

// ---------------- FIREBASE UPLOAD ----------------
void markAttendance(int id) {
  DateTime now = rtc.now();
  String date = String(now.year()) + "-" + String(now.month()) + "-" + String(now.day());
  String period = getPeriod(now.hour());

  if (period == "No-Class") {
    lcd.clear();
    lcd.print("No Class Now");
    delay(2000);
    return;
  }

  String path = String(FIREBASE_HOST) +
    "/Attendance/" + date + "/" + period + "/ID_" + id + ".json?auth=" + FIREBASE_AUTH;

  http.begin(client, path);

  int response = http.GET();
  if (response == 200) {
    lcd.clear();
    lcd.print("Already Marked");
    delay(2000);
    http.end();
    return;
  }

  String payload =
    "{ \"status\":\"Present\","
    "\"time\":\"" + String(now.hour()) + ":" + String(now.minute()) + ":" + String(now.second()) + "\" }";

  http.PUT(payload);

  lcd.clear();
  lcd.print("Attendance OK");
  delay(2000);
  http.end();
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);
  Wire.begin(25, 26);

  lcd.begin(16, 4);
  lcd.backlight();
  lcd.print("Initializing");

  rtc.begin();
  setupWiFi();

  mySerial.begin(57600);
  finger.begin(57600);

  if (!finger.verifyPassword()) {
    lcd.clear();
    lcd.print("FP Error");
    while (1);
  }

  lcd.clear();
  lcd.print("Place Finger");
}

// ---------------- LOOP ----------------
void loop() {
  int id = getFingerprintID();

  if (id > 0) {
    lcd.clear();
    lcd.print("ID: ");
    lcd.print(id);
    delay(1000);
    markAttendance(id);
    lcd.clear();
    lcd.print("Place Finger");
  }

  delay(500);
}
