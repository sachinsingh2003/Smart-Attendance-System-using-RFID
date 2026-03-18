# Smart-Attendance-System-using-RFID

📡 RFID WiFi Attendance System

An IoT-based RFID Attendance System built using NodeMCU (ESP8266), MFRC522 RFID reader, and Google Sheets.
When a user scans an RFID card, the system sends the UID over WiFi to a Google Apps Script, which logs the attendance in Google Sheets and displays the user's name on an OLED display.

🚀 Features

📶 WiFi Enabled Attendance
🪪 RFID Card Authentication
☁️ Google Sheets Cloud Storage
📟 OLED Display Feedback
👤 Displays Student Name Instead of UID
⚡ Real-time Attendance Logging
🔐 Unknown Card Detection

🛠 Hardware Used
Component	Description
NodeMCU ESP8266	WiFi microcontroller
MFRC522 RFID Module	RFID card reader
RFID Cards/Tags	For user identification
OLED Display (SSD1306)	Display messages
Breadboard & Jumper Wires	Connections

🔌 Circuit Connections
RFID → NodeMCU
RFID	NodeMCU
SDA	D4
SCK	D5
MOSI	D7
MISO	D6
RST	D3
GND	GND
3.3V	3.3V
OLED → NodeMCU
OLED	NodeMCU
VCC	3.3V
GND	GND
SDA	D2
SCL	D1

⚙️ Software Used

Arduino IDE
ESP8266 Board Package
Google Apps Script
Google Sheets

Libraries required:

MFRC522
ESP8266WiFi
ESP8266HTTPClient
Adafruit_GFX
Adafruit_SSD1306
SPI
Wire

📊 How It Works

User scans RFID card.
ESP8266 reads the UID.
UID is sent via HTTP request over WiFi.
Google Apps Script receives the UID.
Script checks UID in STUDENTS sheet.

If matched:

Student name is returned.
Attendance stored in ATTENDANCE sheet.
OLED displays:

Welcome
Student Name

If card not registered:

Unknown Card
☁️ Google Sheets Structure
STUDENTS Sheet
UID	NAME
C35FB656	Sachin
ATTENDANCE Sheet
Timestamp	UID	Name

📂 Project Structure
RFID-WIFI-Attendance-System
│
├── code.ino
├── circuit_diagram.png
├── README.md
└── images/

▶️ Setup Instructions

Install Arduino IDE
Install required libraries
Connect hardware as per circuit diagram
Create Google Sheet
Add Google Apps Script Web App
Copy Web App URL into Arduino code
Upload code to NodeMCU

📸 Project Demo

(Optional – add images here)

images/device.jpg
images/oled_display.jpg

🔮 Future Improvements

Avoid duplicate attendance per day
Add IN / OUT timing
Buzzer or LED feedback
Android mobile app interface
Web dashboard for attendance monitoring

👨‍💻 Author

Sachin Rawat

B.Tech Computer Science
Embedded Systems & IoT Enthusiast

⭐ If you like this project

Give it a star ⭐ on GitHub