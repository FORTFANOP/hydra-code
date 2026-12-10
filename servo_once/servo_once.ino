#include <ESP32Servo.h>

const int SERVO_PINS[] = {25, 26, 27};
const int NUM_SERVOS = sizeof(SERVO_PINS) / sizeof(SERVO_PINS[0]);
const unsigned long SWEEP_MS = 3000;  // 0 -> 180 takes 3 s

Servo servos[NUM_SERVOS];

void writeAll(int angle) {
  for (int i = 0; i < NUM_SERVOS; i++) servos[i].write(angle);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].setPeriodHertz(50);                // standard 50 Hz servo signal
    servos[i].attach(SERVO_PINS[i], 500, 2400);  // pulse range (us) for 0..180 deg
  }
  writeAll(0);
  delay(500);
  Serial.println("Moving 0 -> 180 once");

  unsigned long start = millis();
  unsigned long t;
  while ((t = millis() - start) < SWEEP_MS) {
    writeAll(map(t, 0, SWEEP_MS, 0, 180));
    delay(5);
  }
  writeAll(180);
  Serial.println("Done. Holding at 180 deg.");
}

void loop() {
  // Nothing: servos hold 180 deg.
}
