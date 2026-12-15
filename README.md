# ESP32 LED PID Controller

Closed-loop **PID brightness controller** using an **LDR** (`GPIO 34`) and **PWM LED** (`GPIO 18`) on ESP32.

## Features

- 50 Hz (`20 ms`) PID loop with integral anti-windup.
- Live Serial Monitor tuning at `115200` baud (`p=`, `i=`, `d=`, `s=`, `inv`).
- Formatted `Setpoint`, `Actual`, and `PWM` output for the Arduino Serial Plotter.
