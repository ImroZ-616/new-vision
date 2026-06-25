// ===================== INCLUDES =====================
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <WiFi.h>
#include "time.h"
#include "config.h" // this is file for credentials 

// ===================== ENUM: SYSTEM STATES =====================
enum SystemMode {
    HOME_MODE,
    COMMANDS_MODE,
    VOICE_MODE
};

// ===================== GLOBAL STATE =====================
SystemMode currentMode = HOME_MODE;

// Button state tracking (for debouncing)
bool lastB0Reading = HIGH;
bool stableB0State = HIGH;
unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

// ===================== PIN SETUP =========================
const int B0_PIN = 14;

// ==================== DISPLAY CONFIG ====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_ADDR 0x3C

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// NTP Config
const char* ntpServer = "pool.ntp.org";
const long  gmtOffset_sec = 19800;  // IST
const int   daylightOffset_sec = 0;

// Timing control
unsigned long lastClockUpdate = 0;
const unsigned long clockInterval = 1000;

// Cached time
String currentTimeStr = "--:--";
String currentDateStr = "--/--/----";

// Navigation state (for COMMANDS_MODE)
int selectedCommandIndex = 0;

// Wi-Fi status placeholder
bool wifiConnected = false;

// Timing (non-blocking updates)
unsigned long lastUpdate = 0;
const unsigned long updateInterval = 200; // ms

// ===================== COMMAND LIST =====================
const char* commands[] = {
    "OPEN_VSCODE",
    "RUN_SCRIPT",
    "GIT_PULL",
    "SYSTEM_STATUS"
};

const int commandCount = sizeof(commands) / sizeof(commands[0]);

// ===================== FUNCTION DECLARATIONS =====================
void handleButtonInputs();
void updateHomeScreen();
void updateCommandsScreen();
void updateVoiceScreen();

// Utility
void sendCommand(const char* cmd);
void updateWiFiStatus();
void updateTimeCache() ;
bool getWifiStatus();
void drawWifiIcon (int x , int y , bool connected );

// ===================== SETUP =====================
void setup() {
    Serial.begin(115200);

    // buttons setup
    pinMode(B0_PIN, INPUT_PULLUP);

    // I2C init (IMPORTANT for ESP32)
    Wire.begin(21, 22);

    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
        Serial.println("OLED init failed");
        while (1); // stop
    }

    display.clearDisplay();

    // Wi-Fi init (placeholder SSID)
    WiFi.begin(my_ssid, my_passwd);
    delay(1000);
    // now the animation till the wifi connects
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(1,20);
    display.print("connecting to wifi");
    display.display();

    while(!wifiConnected){
        delay(500);
        display.print(".");
        display.display();
        updateWiFiStatus();
    }

    display.print("\n\n\tWifi connected");
    display.display();
    delay(1000);

    // NTP setup
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
}

// ===================== MAIN LOOP =====================
void loop() {
    handleButtonInputs();

    unsigned long now = millis();

    // Non-blocking periodic update
    if (now - lastUpdate >= updateInterval) {
        lastUpdate = now;

        switch (currentMode) {
            case HOME_MODE:
                updateHomeScreen();
                break;

            case COMMANDS_MODE:
                updateCommandsScreen();
                break;

            case VOICE_MODE:
                updateVoiceScreen();
                break;
        }
    }
}

// ===================== INPUT HANDLING =====================
void handleButtonInputs() {
    int reading = digitalRead(B0_PIN);
    bool b0Pressed = false;

    // Detect change in raw signal
    if (reading != lastB0Reading) {
        lastDebounceTime = millis();
    }

    // Check if stable
    if ((millis() - lastDebounceTime) > debounceDelay) {

        if (reading != stableB0State) {
            stableB0State = reading;

            // Detect PRESS event (HIGH → LOW)
            if (stableB0State == LOW) {
                b0Pressed = true;
            }
        }
    }

    lastB0Reading = reading;

    // 🔁 Handle event cleanly
    if (b0Pressed) {
        currentMode = static_cast<SystemMode>((currentMode + 1) % 3);

        Serial.print("Mode Changed To: ");
        Serial.println(currentMode);
    }
}

// ===================== MODE: HOME =====================
void updateHomeScreen() {
    unsigned long now = millis();

    if ( now - lastClockUpdate >= 1000UL ) {
        lastClockUpdate = now ;
        updateTimeCache();
    }

    display.clearDisplay();
    updateWiFiStatus();
    drawWifiIcon(118,8,wifiConnected);

    // -------- TIME (CENTER BIG) --------
    display.setTextSize(2);
    display.setTextColor(WHITE);
    display.setCursor(20, 20);
    display.print(currentTimeStr);
    
    // -------- DATE (BOTTOM) --------
    display.setTextSize(1);
    display.setCursor(20, 45);
    display.print(currentDateStr);

    display.display();
}

// ===================== MODE: COMMANDS =====================
void updateCommandsScreen() {
    display.clearDisplay();
    
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(10,10);
    display.print("Command Mode");
    
    display.setTextSize(1);
    display.setCursor(10, 35);
    display.print("Screen Active");
    
    display.display();
}

// ===================== MODE: VOICE =====================
void updateVoiceScreen() {
    display.clearDisplay();
    
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(10,10);
    display.print("Voice Mode");
    
    display.setTextSize(1);
    display.setCursor(10, 35);
    display.print("Listening...");
    
    display.display();
}
// ===================== UTILITY: SEND COMMAND =====================
void sendCommand(const char* cmd) {
    // Send structured command to laptop
    Serial.print("{\"action\":\"");
    Serial.print(cmd);
    Serial.println("\"}");
}

// ===================== UTILITY: WIFI STATUS =====================
void updateWiFiStatus() {
    wifiConnected = getWifiStatus();
    // drawWifiIcon(118,8,wifiConnected);
}

// ===================== GET WIFI INFO ===========================
bool getWifiStatus() {
    return (WiFi.status() == WL_CONNECTED);
}

// ===================== DRAW WIFI ICON ========================
void drawWifiIcon (int x , int y , bool connected ) {
    if (connected) {
        // Simple "connected" icon
        display.drawCircle(x, y, 2, WHITE);
        display.drawCircle(x, y, 4, WHITE);
        display.drawCircle(x, y, 6, WHITE);
        display.fillCircle(x, y, 1, WHITE);
    } else {
        // Cross icon
        display.drawLine(x-4, y-4, x+4, y+4, WHITE);
        display.drawLine(x+4, y-4, x-4, y+4, WHITE);
    }
}
// ================= TIME UPDATE FUNCTION =================
void updateTimeCache() {
    struct tm timeinfo;

    if (!getLocalTime(&timeinfo)) {
        currentTimeStr = "--:--";
        currentDateStr = "No Time";
        return;
    }

    char timeBuffer[10];
    strftime(timeBuffer, sizeof(timeBuffer), "%H:%M", &timeinfo);
    currentTimeStr = String(timeBuffer);

    char dateBuffer[20];
    strftime(dateBuffer, sizeof(dateBuffer), "%d %b %Y", &timeinfo);
    currentDateStr = String(dateBuffer);
}