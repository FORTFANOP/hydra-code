#include <ESP32Servo.h>

const int SERVO_PIN = 25;
const unsigned long SWEEP_MS = 3000;  // 0 -> 180 takes 3 s (and 180 -> 0 takes 3 s)

Servo servo;

void setup() {
  Serial.begin(115200);
  servo.setPeriodHertz(50);           // standard 50 Hz servo signal
  servo.attach(SERVO_PIN, 500, 2400); // pulse range in microseconds for 0..180 deg
  servo.write(0);
  delay(500);
  Serial.println("Servo sweep test on GPIO 25");
}

void loop() {
  // 0 -> 180
  unsigned long start = millis();
  unsigned long t;
  while ((t = millis() - start) < SWEEP_MS) {
    servo.write(map(t, 0, SWEEP_MS, 0, 180));
    delay(5);
  }
  servo.write(180);
  Serial.println("180");

  // 180 -> 0
  start = millis();
  while ((t = millis() - start) < SWEEP_MS) {
    servo.write(map(t, 0, SWEEP_MS, 180, 0));
    delay(5);
  }
  servo.write(0);
  Serial.println("0");
}
