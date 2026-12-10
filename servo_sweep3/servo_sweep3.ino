#include <ESP32Servo.h>

const int SERVO_PINS[] = {25, 26, 27};
const int NUM_SERVOS = sizeof(SERVO_PINS) / sizeof(SERVO_PINS[0]);
const unsigned long SWEEP_MS = 3000;  // 0 -> 180 takes 3 s (and 180 -> 0 takes 3 s)

Servo servos[NUM_SERVOS];

void writeAll(int angle) {
  for (int i = 0; i < NUM_SERVOS; i++) servos[i].write(angle);
}

void sweep(int from, int to) {
  unsigned long start = millis();
  unsigned long t;
  while ((t = millis() - start) < SWEEP_MS) {
    writeAll(map(t, 0, SWEEP_MS, from, to));
    delay(5);
  }
  writeAll(to);
  Serial.println(to);
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].setPeriodHertz(50);                // standard 50 Hz servo signal
    servos[i].attach(SERVO_PINS[i], 500, 2400);  // pulse range (us) for 0..180 deg
  }
  writeAll(0);
  delay(500);
  Serial.println("3-servo sweep test on GPIO 25, 26, 27");
}

void loop() {
  sweep(0, 180);
  sweep(180, 0);
}
