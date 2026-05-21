# Smart Shelf Condition Monitoring System

A Smart Shelf Condition Monitoring System simulated in Proteus using Arduino UNO programmed in GCC (AVR C). The system monitors 4 shelf slots using IR sensors and indicates each slot's condition using LEDs, with a buzzer/LED alert when the shelf is completely full or completely empty.

---

## Project Overview

In modern storage systems and warehouses, monitoring shelf conditions is important for efficient inventory management and reducing manual inspection efforts. This system detects the presence or absence of items on multiple shelf positions and indicates the condition of each slot at regular intervals using Timer1 interrupt.

---

## Tools & Technologies

- **Microcontroller:** ATmega328P (Arduino UNO)
- **Language:** GCC (AVR C)
- **IDE:** Arduino IDE
- **Simulation:** Proteus 8

---

## Components Used

| Component | Quantity |
|-----------|----------|
| Arduino UNO | 1 |
| IR Sensor Module | 4 |
| Red LED (slot occupied) | 4 |
| Green LED (slot empty) | 4 |
| Buzzer / Alert LED | 1 |
| 220Ω Resistors | 8 |

---

## Pin Configuration

| Component | Arduino Pin | AVR Register |
|-----------|-------------|--------------|
| IR Sensor 1 | D2 | PD2 |
| IR Sensor 2 | D3 | PD3 |
| IR Sensor 3 | D4 | PD4 |
| IR Sensor 4 | D5 | PD5 |
| Buzzer / Alert | D7 | PD7 |
| Red LED 1 (occupied) | A0 | PC0 |
| Red LED 2 (occupied) | A1 | PC1 |
| Red LED 3 (occupied) | A2 | PC2 |
| Red LED 4 (occupied) | A3 | PC3 |
| Green LED 1 (empty) | D8 | PB0 |
| Green LED 2 (empty) | D9 | PB1 |
| Green LED 3 (empty) | D10 | PB2 |
| Green LED 4 (empty) | D11 | PB3 |

---

## System Logic

| Slot State | Red LED | Green LED | Buzzer |
|------------|---------|-----------|--------|
| Item Present (Occupied) | ON | OFF | — |
| No Item (Empty) | OFF | ON | — |
| All 4 Slots Full | All ON | All OFF | ON |
| All 4 Slots Empty | All OFF | All ON | ON |
| Mixed (1–3 items) | Mixed | Mixed | OFF |

---

## Timer1 Configuration

The system uses **Timer1** of ATmega328P to check shelf condition every **1 second** automatically.

| Setting | Value |
|---------|-------|
| Timer | Timer1 (16-bit) |
| Prescaler | 1024 |
| Mode | Normal Overflow |
| Preload Value | 49911 |
| Interrupt | Timer1 Overflow (TOIE1) |

**Formula:**
Timer Count = 65536 - (16,000,000 / 1024 × 1) = 49911

---

## How to Run Simulation

1. Open `Open_Ended_Lab` in Proteus
2. Compile `Smart-shelf.ino` in Arduino IDE
3. Go to `Sketch → Export Compiled Binary` to get `.hex` file
4. Double click Arduino UNO in Proteus and load the `.hex` file
5. Press Play to start simulation
6. Toggle IR sensor barriers to simulate items being placed or removed

---

## IR Sensor Behavior in Proteus

| IR Sensor State | OUT Pin | Meaning |
|----------------|---------|---------|
| Object in front | LOW (0) | Slot Occupied |
| No object | HIGH (1) | Slot Empty |

---

## How to Test

| Test Case | Action | Expected Result |
|-----------|--------|-----------------|
| All Empty | All sensors free | All Green ON + Buzzer ON |
| All Full | All sensors blocked | All Red ON + Buzzer ON |
| Partial | 2 sensors blocked | Mixed LEDs + Buzzer OFF |

---

## License

See [LICENSE](LICENSE) file for details.