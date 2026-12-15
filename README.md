# ESP32 LED PID Controller

Closed-loop **PID brightness controller** on ESP32 that automatically adjusts an LED's PWM duty cycle based on feedback from an **LDR (Light Dependent Resistor)**, with live tuning and real-time graphing in the Arduino Serial Plotter.

## How the Code Works (`LED_PID/LED_PID.ino`)

1. **Configuration (`setup`):**
   - Drives an LED via PWM on **`GPIO 18`** (`LED_PIN`) and reads an LDR voltage divider via 12-bit ADC (`0–4095`) on **`GPIO 34`** (`LDR_PIN`).
   - Starts Serial at **`115200` baud**.
2. **50 Hz PID Loop (`loop`, every `20 ms`):**
   - Reads the raw LDR ADC value and optionally inverts it (`4095 - raw` when `invertSensor` is `true`, so higher numbers represent brighter light when the divider voltage drops with light).
   - Computes:
     - `error = setpoint - input`
     - `integral` accumulated over `dt` and clamped to `[-2000, 2000]` for **anti-windup**
     - `derivative = (error - prevError) / dt`
     - `output = Kp * error + Ki * integral + Kd * derivative`
   - Clamps the output to `0–255` and writes it to the LED with `analogWrite(LED_PIN, pwm)`.
   - Default gains: `setpoint = 3600.0`, `Kp = 0.08`, `Ki = 0.15`, `Kd = 0.002`.
3. **Live Serial Tuning & Plotting:**
   - Parses newline-terminated Serial commands without reflashing:
     - `p=<val>`, `i=<val>`, `d=<val>` — update `Kp`, `Ki`, `Kd`
     - `s=<val>` — update target `setpoint` (`0–4095`)
     - `inv` — toggle `invertSensor`
   - Prints `Setpoint:<val>,Actual:<val>,PWM:<pwm*10>` every 20 ms (`PWM` is scaled `×10` so `0–2550` plots clearly alongside `0–4095` ADC readings).

---

## Setup

### Hardware Components
- ESP32 development board
- 1× LED + current-limiting resistor (e.g., `220 Ω`–`330 Ω`)
- 1× LDR (photoresistor) + fixed resistor (e.g., `10 kΩ`) for a voltage divider

### Wiring

| Component | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| LED Anode (+) via resistor | `GPIO 18` | PWM brightness output (`LED_PIN`) |
| LED Cathode (-) | `GND` | Ground |
| LDR / Resistor divider midpoint | `GPIO 34` | 12-bit ADC input (`LDR_PIN`) |
| Divider rails | `3.3V` & `GND` | Use `3.3V` only (ESP32 ADC max) |

> **Tip:** Point the LED directly at the LDR (a small paper or heat-shrink sleeve around both helps block room light fluctuations and makes the PID response much cleaner).

### Flash the ESP32
1. Open `LED_PID/LED_PID.ino` in the **Arduino IDE**.
2. Select your ESP32 board and USB port under **Tools**.
3. Click **Upload**.

---

## How to See It in Action

1. In Arduino IDE, open **Tools → Serial Plotter** and set the baud rate to **`115200`**.
2. You will see three live curves: **`Setpoint`**, **`Actual`**, and **`PWM`** (scaled `×10`).
3. **Test disturbance rejection:**
   - Partially cover the LDR with your finger—`Actual` dips briefly, `PWM` ramps up to brighten the LED, and `Actual` settles back onto `Setpoint`.
   - Shine a phone flashlight at the LDR—`PWM` drops automatically to dim the LED and keep total brightness at the setpoint.
4. **Tune live via Serial Monitor (`115200` baud, Newline):**
   - Change target brightness: `s=2500`
   - Increase responsiveness or test oscillation: `p=0.25`
   - Adjust steady-state tracking / damping: `i=0.2`, `d=0.005`
   - If moving a flashlight closer causes the LED to get *brighter* instead of dimmer, send `inv` to flip the sensor direction.
