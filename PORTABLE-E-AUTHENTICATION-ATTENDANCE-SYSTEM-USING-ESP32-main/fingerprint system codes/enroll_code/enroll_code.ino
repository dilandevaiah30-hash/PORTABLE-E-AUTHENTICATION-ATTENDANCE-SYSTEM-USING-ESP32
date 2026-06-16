#include <Adafruit_Fingerprint.h>
#include <WiFi.h>
#include <Wire.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <hd44780.h>
#include <hd44780ioClass/hd44780_I2Cexp.h>
#include <RTClib.h>
#include <SoftwareSerial.h>

// WiFi and Firebase credentials
#define WIFI_SSID "abcd"
#define WIFI_PASSWORD "12345678"

// RX and TX pins for SoftwareSerial
#define RX_PIN 16
#define TX_PIN 17

// Initialize RTC, Fingerprint sensor, and LCD
RTC_DS3231 rtc;
SoftwareSerial mySerial(RX_PIN, TX_PIN); // Use SoftwareSerial for the fingerprint sensor
Adafruit_Fingerprint finger(&mySerial);
hd44780_I2Cexp lcd;
WiFiClientSecure client;
HTTPClient http;

void setupWiFi() {
    Serial.println("Connecting to WiFi...");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Connecting WiFi");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    while (WiFi.status() != WL_CONNECTED) {
        delay(1000);
        Serial.print(".");
        lcd.setCursor(0, 1);
        lcd.print(".");
    }

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("WiFi Connected!");
    Serial.println("\nConnected to WiFi");
    client.setInsecure();
    delay(2000);
}

void setupFingerprint() {
    Serial.println("Initializing fingerprint sensor...");
    mySerial.begin(57600);
    finger.begin(57600);

    if (finger.verifyPassword()) {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("FP sensor ready");
        Serial.println("Fingerprint sensor initialized successfully!");
    } else {
        lcd.clear();
        lcd.setCursor(0, 0);
        lcd.print("FP sensor fail");
        Serial.println("Fingerprint sensor not detected. Check wiring!");
        while (1); // Halt if not detected
    }
    delay(2000);
    lcd.clear();
}

// Get fingerprint ID
int getFingerprintID() {
    if (finger.getImage() != FINGERPRINT_OK) return -1;
    if (finger.image2Tz() != FINGERPRINT_OK) return -1;
    if (finger.fingerFastSearch() != FINGERPRINT_OK) return -1;

    int id = finger.fingerID;
    Serial.print("Fingerprint matched with ID: ");
    Serial.println(id);
    return id;
}

void enrollFingerprint(int id) {
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Enrolling ID: ");
    Serial.println(id);
    lcd.setCursor(0, 1);
    lcd.print("Enroll ID: ");
    lcd.print(id);

    while (finger.getImage() != FINGERPRINT_OK);
    if (finger.image2Tz(1) != FINGERPRINT_OK) {
        Serial.println("Error processing image");
        lcd.setCursor(0, 2);
        lcd.print("Error! Retry");
        return;
    }

    Serial.println("Remove finger");
    lcd.setCursor(0, 2);
    lcd.print("Remove finger");
    delay(2000);

    Serial.println("Place finger again");
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Place again");
    while (finger.getImage() != FINGERPRINT_OK);
    if (finger.image2Tz(2) != FINGERPRINT_OK) {
        Serial.println("Error processing image");
        lcd.setCursor(0, 1);
        lcd.print("Error! Retry");
        return;
    }

    if (finger.createModel() == FINGERPRINT_OK && finger.storeModel(id) == FINGERPRINT_OK) {
        Serial.println("Enrollment successful");
        lcd.setCursor(0, 2);
        lcd.print("Success!");
    } else {
        Serial.println("Enrollment failed");
        lcd.setCursor(0, 2);
        lcd.print("Failed!");
    }

    delay(2000);
    lcd.clear();
}

void setup() {
    Serial.begin(115200);
    Wire.begin(25, 26);
    lcd.begin(16, 4);
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("Initializing...");
    rtc.begin();
    setupWiFi();
    setupFingerprint();
    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Ready!");
    delay(2000);
}

void loop() {
    if (Serial.available()) {
        String command = Serial.readStringUntil('\n');
        command.trim(); // Ensure no extra spaces

        if (command.startsWith("enroll")) {
            int id = command.substring(7).toInt();
            if (id > 0) {
                enrollFingerprint(id);  // Trigger enrollment for the provided ID
            } else {
                Serial.println("Invalid ID");
                lcd.clear();
                lcd.setCursor(0, 0);
                lcd.print("Invalid ID");
                delay(2000);
                lcd.clear();
            }
        }
    }

    delay(500); // Add a delay to avoid serial flooding
}
