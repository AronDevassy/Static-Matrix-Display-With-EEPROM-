# Static Matrix Display With EEPROM

An Arduino-based 8×8 LED matrix display that uses EEPROM to store and retrieve custom pixel patterns.

The project allows users to create display patterns by sending binary data through the Serial Monitor. The patterns are saved in EEPROM, allowing the LED matrix to retain its programmed configuration even after the Arduino is powered off or restarted.

## ✨ Features

- **8×8 LED Matrix:** Displays custom pixel patterns using 64 individual LEDs.
- **EEPROM Storage:** Saves display patterns in non-volatile memory.
- **Serial Communication:** Accepts pattern data through the Arduino Serial Monitor.
- **Pattern Writing:** Write custom 8×8 patterns to EEPROM.
- **Pattern Reading:** Retrieve and display stored EEPROM data through Serial Monitor.
- **EEPROM Clearing:** Clear all 64 stored pixel values.
- **Persistent Display:** Restores the saved pattern during startup.

## 🛠️ Hardware & Technologies

### Hardware

- Arduino Uno or compatible microcontroller.
- MAX7219-based 8×8 LED matrix module.
- Jumper wires.
- USB cable for programming and serial communication.

### Libraries

- `LedControl.h` – Controls the MAX7219 LED matrix.
- `EEPROM.h` – Provides access to Arduino EEPROM.
- `Serial` – Handles communication with the computer.

## 🔌 Hardware Connections

### MAX7219 LED Matrix to Arduino

| LED Matrix | Arduino |
|---|---|
| DIN | Pin 12 |
| CS | Pin 11 |
| CLK | Pin 10 |
| VCC | 5V |
| GND | GND |

## 🎮 Serial Commands

The project uses three commands to interact with EEPROM.

| Command | Description |
|---|---|
| `w` + 64 binary digits | Writes a new pattern |
| `r` | Reads the stored pattern |
| `x` | Clears EEPROM data |

### 1. Write Pattern (`w`)

Send `w` followed by 64 binary digits representing the 8×8 LED pattern.

Example:

```text
w0100000001000000010000000111111001000010010000100100001001111110
```

Each digit represents one LED:

- `1` – LED ON
- `0` – LED OFF

The 64 bits are arranged sequentially into eight rows.

### 2. Read Pattern (`r`)

Sending:

```text
r
```

Retrieves the current pattern from the EEPROM and prints the stored values through the Serial Monitor.

### 3. Clear EEPROM (`x`)

Sending:

```text
x
```

Writes zero to all 64 EEPROM addresses, effectively clearing the saved display pattern.

## 🧠 How It Works

### 1. Initialization

During startup, the Arduino initializes the MAX7219 LED matrix and reads 64 values from EEPROM into a Boolean array.

```cpp
for(int i = 0; i < 64; i++){
    int read = EEPROM.read(i);
    array[i] = read;
}
```

### 2. Pattern Representation

The display is represented using a one-dimensional Boolean array containing 64 elements.

Although the physical display is 8×8, the pattern is stored as a linear array.

The index is calculated using:

```cpp
int idx = y * 8 + x;
```

This maps the two-dimensional matrix coordinates into the one-dimensional array.

### 3. Display Rendering

The `Draw()` function iterates through all 64 positions and updates the corresponding LEDs.

```cpp
mat.setLed(0, y, x, array[idx]);
```

### 4. EEPROM Writing

When a write command is received, the program extracts the binary pattern from the serial input.

Each character is converted into a Boolean value and written to its corresponding EEPROM address.

### 5. EEPROM Reading

When the Arduino starts, it restores the stored pattern from EEPROM.

This means the display does not need to be reprogrammed every time the device is restarted.

## 📁 Project Structure

```text
STATIC-MATRIX-EEPROM/
│
├── matrix_eeprom.ino
└── README.md
```

## 🚀 Getting Started

### 1. Install Arduino IDE

Install the Arduino IDE and configure your Arduino board.

### 2. Install Required Library

Install the **LedControl** library through the Arduino IDE Library Manager.

The EEPROM library is included with supported Arduino AVR boards.

### 3. Connect the Hardware

Connect the MAX7219 LED matrix according to the wiring table above.

### 4. Upload the Code

Upload the Arduino sketch to your board.

### 5. Open Serial Monitor

- Set the baud rate to **9600**.
- Send commands to write, read, or clear patterns.
- Use 64 binary digits when writing a new pattern.

## 🔮 Possible Future Improvements

- Display pattern preview before saving.
- Support for multiple stored patterns.
- Pattern selection using physical buttons.
- Custom character editor.
- Scrolling text support.
- Pattern animation.
- Input validation for serial commands.
- EEPROM wear reduction using `EEPROM.update()`.

## 📌 Project Goal

This project demonstrates how non-volatile memory can be integrated with an LED matrix to create a programmable display system.

It explores EEPROM read/write operations, serial communication, Boolean data representation, and hardware-level LED control.

---

**Built with Arduino, MAX7219 and EEPROM.**
