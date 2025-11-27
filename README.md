# Space Impact - ESP32 Recreation

A nostalgic recreation of the classic **Nokia Space Impact** game, built for the ESP32-C3 SuperMini with an OLED display and joystick control.

![Space Impact](https://img.shields.io/badge/Platform-ESP32--C3-blue)
![License](https://img.shields.io/badge/License-MIT-green)

## 🎮 About

This project brings back the beloved Space Impact game from Nokia phones, reimagined for modern microcontrollers. Navigate your spaceship, shoot down alien enemies, and survive as long as possible!

## 🛠️ Hardware Requirements

| Component | Specification |
|-----------|---------------|
| Microcontroller | ESP32-C3 SuperMini |
| Display | SH1106 OLED 128x64 (I2C) |
| Input | Analog Joystick with button |

### Pin Configuration

| Function | GPIO Pin |
|----------|----------|
| SDA (I2C) | GPIO 8 |
| SCL (I2C) | GPIO 9 |
| Joystick Y-Axis | GPIO 0 (Analog) |
| Joystick X-Axis | GPIO 1 (Analog) |
| Joystick Button | GPIO 3 |

## 📦 Dependencies

Install these libraries via Arduino Library Manager:

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- [Adafruit SH110X](https://github.com/adafruit/Adafruit_SH110x)
- Wire (built-in)

## 🚀 Installation

1. Clone this repository:
   ```bash
   git clone https://github.com/yourusername/SpaceImpact-ESP32.git
   ```

2. Open `SpaceImpact.ino` in Arduino IDE

3. Select board: **ESP32C3 Dev Module**

4. Install required libraries (see Dependencies)

5. Upload to your ESP32-C3

## 🎯 How to Play

| Control | Action |
|---------|--------|
| Joystick Up/Down | Move ship vertically |
| Joystick Left/Right | Move ship horizontally |
| Joystick Button | Fire bullets |

### Gameplay
- Destroy alien enemies to earn **10 points** each
- Avoid collisions with enemies
- You have **3 lives** - lose them all and it's game over!
- Press the joystick button to restart after game over

## 📐 Technical Details

- **Display Resolution:** 128x64 pixels
- **Frame Rate:** ~30 FPS
- **Max Bullets:** 5 simultaneous
- **Max Enemies:** 6 on screen
- **Enemy Spawn Rate:** 1 per second
- **Fire Cooldown:** 250ms

## 🔧 Wiring Diagram

```
ESP32-C3 SuperMini
       ┌─────────┐
       │         │
   3V3 ┤         ├ GND
       │         │
 GPIO8 ┤ SDA ────┼──── OLED SDA
 GPIO9 ┤ SCL ────┼──── OLED SCL
       │         │
 GPIO0 ┤ ────────┼──── Joystick VRY
 GPIO1 ┤ ────────┼──── Joystick VRX
 GPIO3 ┤ ────────┼──── Joystick SW
       │         │
       └─────────┘
```

## 📸 Screenshots

*Add photos of your build here!*

## 📄 License

This project is open source and available under the [MIT License](LICENSE).

## 🙏 Acknowledgments

- Original Space Impact game by Nokia
- Adafruit for the excellent display libraries

---

**Enjoy the nostalgia! 🚀👾**