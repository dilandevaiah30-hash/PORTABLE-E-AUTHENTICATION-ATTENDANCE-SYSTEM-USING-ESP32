#include <Adafruit_Fingerprint.h>
#include <SoftwareSerial.h>

// Define pins for SoftwareSerial
#define RX_PIN 16
#define TX_PIN 17

// Initialize SoftwareSerial and fingerprint sensor
SoftwareSerial mySerial(RX_PIN, TX_PIN);
Adafruit_Fingerprint finger(&mySerial);

void setup() {
    Serial.begin(115200);
    Serial.println("Fingerprint Sensor Reset Program");

    // Start the fingerprint sensor
    mySerial.begin(57600);
    finger.begin(57600);

    // Check if the sensor is connected properly
    if (finger.verifyPassword()) {
        Serial.println("Fingerprint sensor detected.");
    } else {
        Serial.println("Fingerprint sensor not detected. Check wiring!");
        while (1); // Halt if no sensor is detected
    }

    // Call the reset function
    resetFingerprintSensor();
}

void loop() {
    // Empty loop; all logic is in setup
}

void resetFingerprintSensor() {
    Serial.println("Attempting to reset the fingerprint database...");
    uint8_t result = finger.emptyDatabase();

    if (result == FINGERPRINT_OK) {
        Serial.println("Fingerprint database successfully reset!");
    } else if (result == FINGERPRINT_PACKETRECIEVEERR) {
        Serial.println("Error: Communication issue with the sensor.");
    } else if (result == FINGERPRINT_BADPACKET) {
        Serial.println("Error: Corrupt data received from the sensor.");
    } else {
        Serial.println("Unknown error occurred while resetting.");
    }
}
