# 🧠 NEW VISION — ESP32 Central Nervous System

## 🚀 Overview

**NEW VISION** is a personal embedded system designed to act as the **central nervous system of a developer workspace**.

It combines:

* Voice interaction
* Real-time system feedback
* Visual expression

All powered by an **ESP32-based edge device** integrated with a laptop.

---

## 🎯 Aim

To build a **physical AI interface** that:

* Listens
* Thinks (via laptop AI models)
* Responds (visually + audibly)

---

## 🧩 Core Objectives

* 🎤 Voice access to laptop terminal
* 🕒 Real-time clock on native display
* 😊 Expression-based UI (helper bot personality)
* 🔊 Audio feedback via speaker

---

## 🏗️ System Architecture

```
        [ USER ]
           │
   (Voice / Button Input)
           │
        ESP32  ←──────→  Laptop (AI Engine)
   (Sensor + Display)        │
           │                 │
     OLED Display       Whisper (STT)
           │                 │
     Speaker Output     LLM (Ollama)
                             │
                        TTS Engine
```

---

## ⚙️ Hardware Components

| Component     | Role                    |
| ------------- | ----------------------- |
| [ESP32][microcontroller]         | Main controller (Brain) |
| [SSD1306 OLED][DISPLAY]  | Visual interface        |
| [INMP441][mic]   | Voice input             |
| [MAX98357A][amp] | Audio output driver     |
| 0.5W Speaker  | Sound output            |
| Push Buttons  | User interaction        |

---

## 🔌 Hardware Connections

### I2C (Display)

| ESP32  | OLED |
| ------ | ---- |
| 3V3    | VCC  |
| GND    | GND  |
| GPIO21 | SDA  |
| GPIO22 | SCL  |

---

### Buttons

| ESP32  | Button          |
| ------ | --------------- |
| GPIO14 | B0 (Mode) |
| GPIO4  | B1              |
| GPIO18 | B2              |
| GPIO19 | B3              |
| GPIO23 | B4              |

> ⚠️ All buttons use **INPUT_PULLUP** → connect other side to GND

---

### I2S — Audio System

#### Shared Clock Lines

| Signal | GPIO | Connected To |
| ------ | ---- | ------------ |
| BCLK   | 14   | Mic + Amp    |
| WS/LRC | 15   | Mic + Amp    |

---

#### Microphone (INMP441)

| ESP32  | Mic |
| ------ | --- |
| GPIO32 | SD  |
| GPIO15 | WS  |
| GPIO14 | SCK |
| GND    | GND |
| 3V3    | VDD |

---

#### Amplifier (MAX98357A)

| ESP32  | Amp  |
| ------ | ---- |
| GPIO25 | DIN  |
| GPIO15 | LRC  |
| GPIO14 | BCLK |

---

## 🧠 Software Design

### System Modes

```cpp
enum SystemMode {
    HOME_MODE,
    COMMANDS_MODE,
    VOICE_MODE
};
```

---

### Behaviour

| Mode     | Function                   |
| -------- | -------------------------- |
| HOME     | Time + Status              |
| COMMANDS | Trigger predefined actions |
| VOICE    | Live voice interaction     |

---

## 🔄 Data Flow

```
[Button Press / Voice]
        ↓
ESP32 (Capture Audio via I2S)
        ↓
Bluetooth Serial → Laptop
        ↓
Speech-to-Text (Whisper)
        ↓
LLM Processing (Ollama)
        ↓
Text-to-Speech
        ↓
Audio वापस ESP32
        ↓
Speaker Output 🔊
```

---

## 🖥️ Laptop Companion

### Requirements

```bash
pip install pybluez openai-whisper ollama pyttsx3 numpy soundfile scipy
```

---

### AI Setup

```bash
ollama pull mistral
ollama serve
```

---

### Run

```bash
python3 watch_companion.py
```

---

## ⚡ Key Design Principles

* 🔁 **Non-blocking firmware** (millis based)
* 🎯 **Mode-based architecture**
* 🔌 **Shared I2S bus (no conflict switching)**
* 🧠 **Edge + Host hybrid intelligence**
* 🪶 **Lightweight UI, heavy backend**

---

## ⚠️ Engineering Notes

* Avoid floating pins → always use pull-ups
* Ensure **16 kHz sample rate consistency**
* Never run mic + speaker I2S simultaneously
* Check OLED I2C address (0x3C vs 0x3D)
* Debounce all buttons properly

---

## 🔮 Future Scope

* 🤖 Animated expressions on OLED
* 🧠 Wake-word detection (no button needed)
* 📡 Wi-Fi + cloud integration
* 🖥️ Direct terminal control (SSH bridge)
* 🧬 Personality engine (state-based emotions)

---

## 🧑‍💻 Author Vision

> “Not just a device…
> but a system that *feels alive* on your desk.”

---

## 🏁 Status

🚧 In Development — transitioning from smartwatch → CNS system






[amp]:https://robokits.co.in/sensors/sound/max98357-i2s-3w-class-d-amplifier-interface-audio-decoder-module-filterless-board-for-raspberry-pi-esp32?srsltid=AfmBOopEfvbtRAZEa8A0NqNnOfvv3fKMINRZQZTAsBrQCFsRW6-fiQf2Tvs
[mic]:https://www.google.com/aclk?sa=L&ai=DChsSEwjNvtWPhpuVAxVHEYMDHRReIw0YACICCAEQChoCc2Y&co=1&gclid=CjwKCAjwuuPRBhAnEiwA2Ji8eu34K90P8OLug5xS5bVec8o2d6Xpz7-jGkSf8vgGqkQUKSQqSXTashoCS_AQAvD_BwE&cid=CAASZeRoY2Y1FgBEDF26FgWEFasu1G5xMHotV32nP-729Wox_euJUUmlP_RXg3l1Df3Inw2OrGMf7h3B9b0CiWTguQMkZpx4P8K-PigLDtJ5sk3q99vtaY67bvj9JlPp2qaN4Haf1-wH&cce=2&sig=AOD64_2a1Wf4vOrD3RQyCllgEE3_t83SCg&ctype=5&q=&ved=2ahUKEwiF3s6PhpuVAxX8cGwGHYhqOKkQ5bgDKAB6BAgKEAs&adurl=
[DISPLAY]: https://robocraze.com/products/0-96in-oled-display-module-4pin?variant=40192586645657&country=IN&currency=INR&utm_medium=product_sync&utm_source=google&utm_content=sag_organic&utm_campaign=sag_organic&campaignid=22114711878&adgroupid=&keyword=&device=c&gad_source=1&gad_campaignid=22124708836&gclid=CjwKCAjw0dPRBhAPEiwAE5vTTtB2pOosa1h-hSsW4aUZJxJgzP6xB4-1iUmfsCz1IEMTIpXf7ZMTsxoC48AQAvD_BwE
[microcontroller]: https://robu.in/product/esp-wroom-32-wifi-bluetooth-networking-smart-component-development-board/?gad_source=4&gad_campaignid=17413441824&gclid=CjwKCAjw0dPRBhAPEiwAE5vTTub9dy-XCyU5TqJPH2LHzwRGlTahVgFwhWjHYHfe_U1o0G56Ze6oURoChA8QAvD_BwE
