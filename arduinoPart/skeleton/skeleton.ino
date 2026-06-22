// ===================== INCLUDES =====================
#include <Arduino.h>

// ===================== FUNCTION DECLARATIONS =====================
// Moving these to the top ensures PlatformIO knows they exist before they are called!
void handleButtonInputs();
void updateHomeScreen();
void updateCommandsScreen();
void updateVoiceScreen();
void sendCommand(const char* cmd);
void updateWiFiStatus();

// ===================== ENUM: SYSTEM STATES =====================
enum SystemMode {
    HOME_MODE,
    COMMANDS_MODE,
    VOICE_MODE
};

// ===================== GLOBAL STATE =====================
SystemMode currentMode = HOME_MODE;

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

// ===================== SETUP =====================
void setup() {
    Serial.begin(115200);

    // TODO: Init display
    // TODO: Init buttons
    // TODO: Init Wi-Fi

    // Initial screen draw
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
    // TODO: Clear display

    // -------- TIME / DATE --------
    // TODO: Fetch time from RTC / NTP
    // Example placeholder:
    // drawText(0, 0, "12:45 PM");
    // drawText(0, 10, "22 Jun 2026");

    // -------- WIFI STATUS --------
    updateWiFiStatus();

    if (wifiConnected) {
        // TODO: Draw Wi-Fi icon (connected)
    } else {
        // TODO: Draw Wi-Fi icon (disconnected)
    }

    // TODO: display.display();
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
    // TODO: Replace with actual WiFi.status()

    // Example:
    // wifiConnected = (WiFi.status() == WL_CONNECTED);

    // Placeholder toggle simulation (remove later)
    static bool toggle = false;
    toggle = !toggle;
    wifiConnected = toggle;
}