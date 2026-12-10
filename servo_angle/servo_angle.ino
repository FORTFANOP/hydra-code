#include <ESP32Servo.h>

// ---- Change this to the angle you want (0 to 180) ----
const int TARGET_ANGLE = 30;

const int SERVO_PINS[] = {25, 26, 27};
const int NUM_SERVOS = sizeof(SERVO_PINS) / sizeof(SERVO_PINS[0]);

Servo servos[NUM_SERVOS];

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < NUM_SERVOS; i++) {
    servos[i].setPeriodHertz(50);                // standard 50 Hz servo signal
    servos[i].attach(SERVO_PINS[i], 500, 2400);  // pulse range (us) for 0..180 deg
    servos[i].write(TARGET_ANGLE);               // go to the angle and hold there
  }
  Serial.print("Servos on GPIO 25, 26, 27 set to ");
  Serial.print(TARGET_ANGLE);
  Serial.println(" deg. Holding.");
}

void loop() {
  // Nothing to do: servos keep holding TARGET_ANGLE.
}
