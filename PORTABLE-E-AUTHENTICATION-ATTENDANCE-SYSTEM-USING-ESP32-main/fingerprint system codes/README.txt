# Portable E-Authentication Attendance System Using ESP32

A portable, secure attendance system using **ESP32** and **fingerprint authentication**.  
The system prevents proxy attendance, records time-stamped entries using an RTC, and uploads attendance data to a cloud database in real time.

---

## 🔍 Overview

This project uses biometric authentication to automate attendance marking.  
Each user is verified using a fingerprint sensor, and attendance is recorded only once per period per day.  
The system is compact, portable, and suitable for classrooms and workplaces.

---

## ✨ Features

- Fingerprint-based authentication  
- Portable ESP32 platform  
- Real-time cloud data upload  
- Date & time stamping using DS3231 RTC  
- Period-wise attendance logic  
- Duplicate attendance prevention  
- LCD status display  

---

## 🛠️ Hardware Requirements

- ESP32 Development Board  
- Fingerprint Sensor (R305 / R307)  
- DS3231 RTC Module  
- 16×4 I2C LCD  
- Power Supply / Battery  

---

## 💻 Software Requirements

- Arduino IDE  
- Firebase Realtime Database  
- Adafruit Fingerprint Sensor Library  
- RTClib  
- ESP32 WiFi Libraries  

---

## ⚙️ System Working

1. ESP32 initializes WiFi, RTC, LCD, and fingerprint sensor  
2. User places a finger on the sensor  
3. Fingerprint ID is verified  
4. Current date, time, and period are fetched using RTC  
5. Attendance is checked for duplicates  
6. If not marked, data is uploaded to Firebase  
7. LCD displays attendance status  

---

## 🗂️ Firebase Data Structure

