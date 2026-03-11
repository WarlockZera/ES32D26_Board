# ES32D26_Board Library

A comprehensive Arduino library for the ES32D26 industrial automation board, providing easy-to-use functions for digital inputs, relays, analog I/O, and RS485 communication.

## Features

- **Digital Inputs**: Read 8 digital inputs using a 74HC165 shift register.
- **Relays**: Control 8 relays using a 74HC595 shift register.
- **Analog Inputs**: Read 8 analog inputs (0-4095) using the ESP32's ADC.
- **Analog Outputs**: Generate 2 analog outputs (0-255) using DAC.


## Installation

1.  Open the Arduino IDE.
2.  Go to **Sketch** > **Include Library** > **Manage Libraries...**.
3.  Search for "ES32D26_Board".
4.  Click **Install**.

Alternatively, you can manually install the library:
1.  Clone or download this repository.
2.  Copy the `ES32D26_Board` folder to your Arduino libraries directory (usually `Documents/Arduino/libraries`).

## Usage

### Basic Setup

```cpp
#include <ES32D26.h>

ES32D26 board;

void setup() {
  board.begin();
}

void loop() {
  // Your code here
}
```

### Digital Inputs

```cpp
// Read all 8 inputs at once
byte inputs = board.readInputs();

// Read a specific input (1-8)
bool state = board.readDI(3);
```

### Relays

```cpp
// Turn a relay on (1-8)
board.relayOn(5);

// Turn a relay off (1-8)
board.relayOff(5);

// Write a specific state (true/false)
board.relayWrite(2, true);
```

### Analog Inputs

```cpp
// Read an analog input (1-8)
int value = board.readAI(1);
```

### Analog Outputs

```cpp
// Write an analog output (1-2)
board.writeAO(1, 128); // 0-255
```



## Pinout

| Component | Pin | Description |
|-----------|-----|-------------|
| **74HC595** | 22 | Clock |
| | 23 | Latch |
| | 12 | Data |
| | 13 | Output Enable |
| **74HC165** | 0 | Load |
| | 2 | Clock |
| | 15 | Data |
| **Analog In** | 14, 33, 27, 32, 34, 39, 35, 36 | AI 1-8 |
| **Analog Out** | 25, 26 | AO 1-2 |


## License

This library is open-source and available under the MIT License.