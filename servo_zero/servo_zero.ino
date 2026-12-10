#include <ESP32Servo.h>

const int SERVO_PINS[] = {25, 26, 27};
const int NUM_SERVOS = sizeof(SERVO_PINS) / sizeof(SERVO_PINS[0]);

Servo servos[NUM_SERVOS];

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].setPeriodHertz(50);                // standard 50 Hz servo signal
    servos[i].attach(SERVO_PINS[i], 500, 2400);  // pulse range (us) for 0..180 deg
    servos[i].write(0);                          // go to 0 deg and hold there
  }
  Serial.println("Servos on GPIO 25, 26, 27 set to 0 deg. Holding.");
}

void loop() {
  // Nothing to do: servos keep holding 0 deg.
}
