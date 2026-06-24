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
    // TODO: Replace with actual digitalRead + debouncing

    bool b0 = false; // Mode switch
    bool b1 = false; // Up
    bool b2 = false; // Down
    bool b3 = false; // Select
    bool b4 = false; // Back

    // -------- MODE SWITCH --------
    if (b0) {
        currentMode = static_cast<SystemMode>((currentMode + 1) % 3);
    }

    // -------- MODE-SPECIFIC INPUT --------
    switch (currentMode) {

        case COMMANDS_MODE:
            if (b1) {
                selectedCommandIndex--;
                if (selectedCommandIndex < 0)
                    selectedCommandIndex = commandCount - 1;
            }

            if (b2) {
                selectedCommandIndex++;
                if (selectedCommandIndex >= commandCount)
                    selectedCommandIndex = 0;
            }

            if (b3) {
                sendCommand(commands[selectedCommandIndex]);
            }
            break;

        case VOICE_MODE:
            if (b3) {
                // TODO: Trigger voice capture
            }
            break;

        default:
            break;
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
    // TODO: Clear display

    // -------- DISPLAY COMMAND LIST --------
    for (int i = 0; i < commandCount; i++) {
        if (i == selectedCommandIndex) {
            // TODO: Highlight selected item
            // drawText(0, i * 10, "> " + String(commands[i]));
        } else {
            // drawText(0, i * 10, "  " + String(commands[i]));
        }
    }

    // TODO: display.display();
}

// ===================== MODE: VOICE =====================
void updateVoiceScreen() {
    // TODO: Clear display

    // Placeholder UI
    // drawText(0, 20, "VOICE MODE");
    // drawText(0, 35, "Press Select");

    // TODO: display.display();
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