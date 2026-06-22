#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Screen dimensions
#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 

// I2C Pin definitions from your connections table
#define I2C_SDA 21
#define I2C_SCL 22

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
// 0x3C is the standard default I2C address for these small OLED screens
#define SCREEN_ADDRESS 0x3C 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup() {
    Serial.begin(115200);
    delay(1000); // Give serial monitor time to connect
    Serial.println("--- ESP32 OLED Test Starting ---");

    // Initialize custom I2C pins from your table
    Wire.begin(I2C_SDA, I2C_SCL);

    // Initialize the display hardware
    if(!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
        Serial.println(F("CRITICAL ERROR: SSD1306 allocation failed!"));
        Serial.println(F("Please verify your VCC, GND, D21, and D22 wiring paths."));
        while(true); // Halt execution if screen isn't found
    }

    Serial.println("Display initialized successfully!");

    // Clear the standard Adafruit splash logo out of the buffer
    display.clearDisplay();

    // Configure text options
    display.setTextSize(2);          // Scaled text size (1 is tiny, 2 is readable)
    display.setTextColor(SSD1306_WHITE); // Draw white text color
    display.setCursor(10, 20);       // Position cursor near center (X=10, Y=20)

    // Write message to local buffer memory
    display.println("Hello,");
    display.setCursor(10, 40);
    display.println("World!");

    // Push the raw drawing memory onto the actual physical display hardware
    display.display(); 
}

void loop() {
    // Keep loop empty for the baseline text verification test
}