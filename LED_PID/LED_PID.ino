const int LED_PIN = 18;
const int LDR_PIN = 34;

// --- PID Settings ---
double setpoint = 3600.0;   // Target LDR reading (0 - 4095)
double Kp = 0.08;
double Ki = 0.15;
double Kd = 0.002;

// Set to true if shining a light makes the LDR reading DROP instead of rise
bool invertSensor = true;

double integral = 0.0;
double prevError = 0.0;
unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // 0 - 4095
  lastTime = millis();
}

void loop() {
  // 1. Live tuning via Serial Monitor (e.g. type: p=0.1 or s=2500)
  if (Serial.available()) {
    String cmd = Serial.readStringUntil('\n');
    cmd.trim();
    if (cmd.startsWith("p=")) Kp = cmd.substring(2).toFloat();
    else if (cmd.startsWith("i=")) Ki = cmd.substring(2).toFloat();
    else if (cmd.startsWith("d=")) Kd = cmd.substring(2).toFloat();
    else if (cmd.startsWith("s=")) setpoint = cmd.substring(2).toFloat();
    else if (cmd == "inv") invertSensor = !invertSensor;
  }

  // 2. Run PID every 20ms (50 Hz)
  unsigned long now = millis();
  if (now - lastTime >= 20) {
    double dt = (now - lastTime) / 1000.0;
    lastTime = now;

    int raw = analogRead(LDR_PIN);
    double input = invertSensor ? (4095 - raw) : raw;

    double error = setpoint - input;
    integral += error * dt;
    integral = constrain(integral, -2000, 2000); // Anti-windup
    double derivative = (error - prevError) / dt;
    prevError = error;

    double output = (Kp * error) + (Ki * integral) + (Kd * derivative);
    int pwm = constrain((int)output, 0, 255);

    analogWrite(LED_PIN, pwm);

    // 3. Format for Arduino Serial Plotter
    Serial.print("Setpoint:");
    Serial.print(setpoint);
    Serial.print(",Actual:");
    Serial.print(input);
    Serial.print(",PWM:");
    Serial.println(pwm * 10); // Scaled x10 so it's easy to see on the graph
  }
}