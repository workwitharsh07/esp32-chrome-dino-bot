# 🦖 ESP32 Chrome Dino Bot

![ESP32](https://img.shields.io/badge/ESP32-Dev%20Board-blue)
![Arduino](https://img.shields.io/badge/Arduino-IDE-00979D)
![Works Offline](https://img.shields.io/badge/Works-Offline-brightgreen)
![License](https://img.shields.io/badge/License-MIT-yellow)

Play the offline Chrome Dino game with no hands and no internet. An **LDR sensor** spots the cactus and a **servo** presses the spacebar. Works in light and dark mode, and restarts the game by itself after a crash.

![Dino Bot Demo](demo.gif)

📺 **Full video:** [add your YouTube link here]

---

## 📑 Contents

[Quick Start](#-quick-start) · [Features](#-features) · [Hardware](#%EF%B8%8F-hardware-required) · [Wiring](#-wiring) · [Setup](#-setup) · [How to Use](#-how-to-use) · [Positioning](#-positioning-the-sensor) · [Customization](#%EF%B8%8F-customization) · [Troubleshooting](#%EF%B8%8F-troubleshooting)

---

## ⚡ Quick Start

1. **Wire it:** servo and LDR module to the ESP32 (6 wires, see [Wiring](#-wiring)).
2. **Upload** `dino_bot/dino_bot.ino` (install the **ESP32Servo** library first).
3. **Stick the LDR** on the screen just right of the dino, and set the pot on the module.
4. **Press EN (reset)** with the road clear, then start the game.

---

## ✨ Features

- 🌐 Works fully offline, with no Wi-Fi or app needed
- 👁️ LDR sensor detects obstacles on the screen
- 🦾 Servo presses the spacebar to jump
- 🌙 Works in **light and dark mode**
- 🔁 Learns the new background when the game switches between day and night
- 🔄 Restarts the game automatically after a crash
- ⏱️ Adjustable jump delay, key press time and debounce
- 🔇 Filters screen flicker
- 🔋 Needs only one 5 V USB source
- 📚 Only one extra library: **ESP32Servo**

**How it works:** the ESP32 remembers what the sensor sees when the road is clear. When a cactus enters the sensor's spot, the signal changes and the servo taps the spacebar. It reacts to a *change*, not a brightness level, which is why dark mode works too.

```
Screen ──light──► LDR module ──DO──► ESP32 ──signal──► Servo ──► Spacebar
```

---

## 🛠️ Hardware Required

| Component | Quantity |
|-----------|:--------:|
| ESP32 Development Board (30-pin DevKit) | 1 |
| LDR Sensor Module (VCC, GND, DO) | 1 |
| Servo Motor (SG90 or similar) | 1 |
| Jumper Wires | 6 |
| USB Data Cable | 1 |
| USB Power Source (charger, power bank or laptop) | 1 |
| Black tape or a short tube (to shade the LDR) | 1 |
| Double-sided tape or a small stand (to hold the servo) | 1 |

---

## 🔌 Wiring

![ESP32 Chrome Dino Bot Circuit Diagram](circuit.webp)

| Part | Wire | ESP32 Pin |
|------|------|:---------:|
| Servo | Red | VIN (5 V) |
| Servo | Brown / Black | GND |
| Servo | Orange / Yellow (signal) | GPIO27 |
| LDR module | GND | GND |
| LDR module | VCC | GPIO25 |
| LDR module | DO | GPIO34 |

All connections are on the **VIN side** of the board.

> ⚠️ The LDR module is powered from **GPIO25**, which the sketch drives high at start-up (3.3 V). Do not connect the LDR module's VCC to VIN (5 V), because its DO output would then be 5 V and ESP32 pins are not 5 V tolerant. Always connect the servo GND to the ESP32 GND.

---

## 🚀 Setup

**Software:** Arduino IDE, the **esp32 by Espressif Systems** board package, and the **ESP32Servo** library (Library Manager).

1. Download this repository (**Code → Download ZIP**) and extract it, or clone it.
2. Open `dino_bot.ino` in Arduino IDE. It must be inside a folder named `dino_bot`.
3. Install **ESP32Servo** from **Sketch → Include Library → Manage Libraries**.
4. Connect the ESP32 with the USB cable.
5. Select these under **Tools**:

| Setting | Value |
|---------|-------|
| Board | ESP32 Dev Module |
| Upload Speed | 921600 |
| Port | Your ESP32's COM port |

6. Click **Upload**.
7. Open the Serial Monitor at **115200 baud**. You will see `JUMP` each time the bot jumps.

---

## 📲 How to Use

1. Open `chrome://dino` in Chrome, or turn off Wi-Fi to get the offline game.
2. Set the screen to **maximum brightness** and zoom the page to 200 to 300 % so obstacles look bigger.
3. Stick the LDR **flat against the screen**, just to the right of the dino and at cactus height. Shade it from room light with tape or a short tube.
4. Turn the small pot on the LDR module until its LED is right at the switching point on the plain background, and flips when a cactus passes.
5. Place the servo arm just above the spacebar. Adjust `ANGLE_REST` and `ANGLE_PRESS` if it presses too much or too little.
6. Press the **EN** (reset) button **with the road clear**. The sketch learns the background at start-up.
7. Start the game and watch the bot play.

> 🌙 **Using dark mode?** The cactus is light grey on a dark screen, so the LDR sees a *brighter* spot. Set the pot on the dark background so a small increase in light flips the module's LED, use maximum brightness, and shade the LDR well. The game inverts its colours now and then. The bot relearns the new background after about 1.2 seconds and may make one extra jump at the switch.

---

## 🎯 Positioning the Sensor

| Sensor position | Result |
|-----------------|--------|
| Too close to the dino | Jumps too late and hits the cactus |
| Too far from the dino | Jumps too early and lands on the cactus |

Start about one dino-width to the right of the dino, then move it a little at a time. Tune it at the speed where it fails most often. You can also fine-tune with `JUMP_DELAY_MS`.

---

<details>
<summary><h2>⚙️ Customization</h2></summary>

| Setting | Default | Purpose |
|---------|---------|---------|
| `DO_PIN` | 34 | LDR module DO pin |
| `SENSOR_VCC_PIN` | 25 | Pin that powers the LDR module |
| `SERVO_PIN` | 27 | Servo signal pin |
| `ANGLE_REST` | 100 | Servo angle with the arm up |
| `ANGLE_PRESS` | 70 | Servo angle pressing the spacebar |
| `PRESS_MS` | 45 | Key hold time (longer gives a longer jump) |
| `JUMP_DELAY_MS` | 0 | Wait before jumping. Increase if it jumps too early |
| `DEBOUNCE_MS` | 5 | Obstacle must last this long. Increase if it jumps on its own |
| `COOLDOWN_MS` | 300 | Minimum gap between jumps |
| `LEARN_MS` | 1200 | A change lasting this long is treated as a new background |
| `IDLE_RESTART_MS` | 8000 | Time without a jump before the bot taps space to restart |

</details>

<details>
<summary><h2>⚠️ Troubleshooting</h2></summary>

| Problem | Solution |
|---------|----------|
| `ESP32Servo.h` not found (red line) | Install **ESP32Servo** from Library Manager |
| Cactus not detected | Zoom the page, touch the LDR to the screen, shade it, and set the pot at the switching point |
| Jumps on its own | Shade the LDR from room light and increase `DEBOUNCE_MS` |
| Jumps too early | Increase `JUMP_DELAY_MS` or move the sensor closer to the dino |
| Jumps too late | Set `JUMP_DELAY_MS` to 0 and move the sensor further from the dino |
| Keeps jumping after the day/night switch | Wait about 1.2 seconds for it to relearn, or press **EN** with the road clear |
| Servo doesn't press the key | Adjust `ANGLE_REST` and `ANGLE_PRESS`, and check the servo is on VIN with a common GND |
| ESP32 resets when the servo moves | Use a better USB cable or power source |
| Upload to board fails | Check the cable and port, or hold **BOOT** while the upload starts |
| Compile error | Check that the board is ESP32 Dev Module and read the first `error:` line |

**Test the sensor on its own:** upload this and open the Serial Monitor at 115200 baud. The number should change when you cover the LDR with your finger.

```cpp
void setup() {
  Serial.begin(115200);
  pinMode(25, OUTPUT); digitalWrite(25, HIGH);
  pinMode(34, INPUT);
}
void loop() {
  Serial.println(digitalRead(34));
  delay(50);
}
```

**Serial Monitor messages:** `Rest state = 0/1` is the clear-road state learned at start-up, `JUMP` means the servo pressed the key, and `Relearned background` means the day/night switch was detected.

</details>

<details>
<summary><h2>📌 Limitations and Ideas</h2></summary>

**Limitations**

- One sensor means the jump timing cannot be perfect as the game speeds up
- It only jumps and does not duck, so flying birds will end a run
- Results depend on screen brightness, sensor placement and the pot setting

**Ideas for the future**

- A second LDR higher up to detect birds and duck
- Speed-based jump timing
- An OLED display showing jump count and status

</details>

---

## ⭐ Support

If you found this project helpful, consider giving this repository a **⭐ Star**.

Your support helps **LifeTronix** create more open-source Arduino, ESP32, IoT, and Robotics projects.

---

## 📄 License

This project is licensed under the **MIT License**.

---

<p align="center">
Made with ❤️ by <strong>LifeTronix</strong>
</p>
