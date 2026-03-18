#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>

unsigned long lastActionTime = 0;
#define IDLE_TIMEOUT 60000   // 1 minute
bool idleShown = false;



/* ================= OLED CONFIG ================= */
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET   -1
#define OLED_ADDR    0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

/* ================= RFID CONFIG ================= */
#define SS_PIN   D4
#define RST_PIN  D3

MFRC522 rfid(SS_PIN, RST_PIN);

/* ================= WIFI CONFIG ================= */
const char* ssid     = "ESP_RFID";
const char* password = "2920031349";

String server = "https://script.google.com/macros/s/AKfycbxNydP_H8h7ya0ZRid1kfZYBp2jaGXTn0GWul-U3GKf7ZcrisUvQLjCJLlnvvQaV5chAg/exec";


/* ================= FUNCTION DECLARATIONS ================= */
void connectWiFi();
void initOLED();
void initRFID();
String readRFID();
String sendUIDToServer(String uid);

/* OLED UI */
void drawCenteredText(String text, int y, int size);
void showBootScreen();
void showIdleScreen();
void showScanning();
void showSuccess(String name);
void showError();


/* ================= SETUP ================= */
void setup() {
  Serial.begin(115200);

  initOLED();   // ✅ OLED FIRST (VERY IMPORTANT)

  // SHOW CONNECTING
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0, 20);
  display.print("Connecting WiFi");
  display.display();

  connectWiFi();     // WiFi Connection
  initRFID();        // RFID Initialization

  showBootScreen();
  showIdleScreen();
  lastActionTime = millis();

  Serial.println("System Ready...");
}


/* ================= LOOP ================= */
void loop() {

  
 // ---------- IDLE SCREEN ----------
if (millis() - lastActionTime > IDLE_TIMEOUT) {
  if (!idleShown) {
    showIdleScreen();
    idleShown = true;
  }
}

  String uid = readRFID();
  if (uid == "") return;

  lastActionTime = millis();   // activity detected

  showScanning();

  if (WiFi.status() != WL_CONNECTED) {
    showStatus("NO WIFI");
    return;
  }

  String response = sendUIDToServer(uid);
  response.trim();

  Serial.print("RAW RESPONSE: [");
  Serial.print(response);
  Serial.println("]");

  String status = response;
  String cardHolderName = "";

  int sep = response.indexOf('|');
  if (sep > 0) {
    status = response.substring(0, sep);
    cardHolderName = response.substring(sep + 1);
  }

  if (status == "IN") {
    showStatus("IN SUCCESS");
  //  delay(2500);
  //  showNameWithSmile(cardHolderName);
  }
  else if (status == "OUT") {
    showStatus("OUT SUCCESS");
  //  delay(2500);
  }
  else if (status == "IGNORE") {
    showStatus("WAIT 2 MIN");
  //  delay(2500);
  }
  else if (status == "UNKNOWN") {
    showError();
  //  delay(2500);
  }
  else {
    showStatus("SERVER ERR");
  }

  delay(2000);

  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}


/* ================= FUNCTION DEFINITIONS ================= */

/* -------- WIFI CONNECTION -------- */
void connectWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);

  int retry = 0;
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    if (++retry > 30) {
      Serial.println("\nWiFi Connection Failed");
      return;
    }
  }

  // -------- WIFI CONNECTED --------
  display.clearDisplay();
  display.setCursor(0, 20);
  display.println("WiFi Connected");
  display.display();
  delay(1500);

  Serial.println("\nWiFi Connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

/* -------- OLED INITIALIZATION -------- */
void initOLED() {
  Wire.begin(D2, D1);   // SDA, SCL

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not detected");
    while (1);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
}

/* -------- RFID INITIALIZATION -------- */
void initRFID() {
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("RFID Reader Initialized");
}

/* -------- READ RFID CARD UID -------- */
String readRFID() {

  if (!rfid.PICC_IsNewCardPresent()) return "";
  if (!rfid.PICC_ReadCardSerial())   return "";

  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }

  uid.toUpperCase();
  return uid;
}

/* -------- SEND UID TO GOOGLE SCRIPT -------- */
String sendUIDToServer(String uid) {

  WiFiClientSecure client;
  client.setInsecure();   // Required for HTTPS

  HTTPClient https;
  https.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  String url = server + "?uid=" + uid; 
  Serial.println("Sending URL:");
  Serial.println(url);

  String payload = "";

  if (https.begin(client, url)) {
    int httpCode = https.GET();

    Serial.print("HTTP Code: ");
    Serial.println(httpCode);

    if (httpCode == HTTP_CODE_OK) {
      payload = https.getString();
    }
    https.end();
  }

  return payload;
}

/* -------- OLED DISPLAY FUNCTION -------- */
void drawCenteredText(String text, int y, int size) {
  int16_t x1, y1;
  uint16_t w, h;

  display.setTextSize(size);
  display.getTextBounds(text, 0, y, &x1, &y1, &w, &h);
  int x = (SCREEN_WIDTH - w) / 2;
  display.setCursor(x, y);
  display.println(text);
}

void showBootScreen() {
  display.clearDisplay();
  drawCenteredText("RFID", 10, 2);
  drawCenteredText("ATTENDANCE", 30, 1);
  display.drawLine(10, 55, 118, 55, WHITE);
  display.display();
  delay(1500);
}

void showScanning() {
  for (int i = 0; i < 3; i++) {
    display.clearDisplay();
    drawCenteredText("Scanning", 20, 2);
    display.setCursor(70, 40);
    display.print(String(i + 1) + "/3");
    display.display();
    delay(300);
  }
}

void showSuccess(String name) {
  display.clearDisplay();

  display.drawCircle(64, 12, 10, WHITE);
  display.drawLine(60, 12, 63, 16, WHITE);
  display.drawLine(63, 16, 69, 8, WHITE);

  drawCenteredText("WELCOME", 30, 1);
  drawCenteredText(name, 45, 2);
  display.display();
}

void showError() {
  display.clearDisplay();

  display.drawCircle(64, 12, 10, WHITE);
  display.drawLine(58, 6, 70, 18, WHITE);
  display.drawLine(70, 6, 58, 18, WHITE);

  drawCenteredText("ACCESS", 30, 1);
  drawCenteredText("DENIED", 45, 2);
  display.display();
}

void showStatus(String msg) {
  display.clearDisplay();

  display.drawRect(0, 0, 128, 64, WHITE);

  drawCenteredText("ATTENDANCE", 8, 1);
  drawCenteredText(msg, 30, 2);

  display.display();
}


void showIdleScreen() {
  display.clearDisplay();
  display.drawRect(0, 0, 128, 64, WHITE);

  drawCenteredText("WELCOME", 18, 2);
  drawCenteredText("Scan your card", 40, 1);

  display.display();
}

void showNameWithSmile(String name) {
  display.clearDisplay();

  display.setTextSize(1);
  display.setCursor(0, 10);
  display.print(name);

  // small smile face 🙂
  display.drawCircle(100, 20, 8, WHITE);     // face
  display.fillCircle(97, 18, 1, WHITE);      // left eye
  display.fillCircle(103, 18, 1, WHITE);     // right eye
  display.drawLine(96, 23, 104, 23, WHITE);  // smile

  display.display();
  delay(2500);

  showIdleScreen();
}

