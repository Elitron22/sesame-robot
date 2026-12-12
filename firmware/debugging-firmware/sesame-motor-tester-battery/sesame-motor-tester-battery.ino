#include <Arduino.h>
#include <ESP32Servo.h>

// LOLIN S2 Mini con cableado manual: servo R1 (motor 0).
constexpr int servoPin = 1;
constexpr int minPulse = 732;
constexpr int maxPulse = 2929;
constexpr unsigned long startupDelayMs = 5000;
constexpr unsigned long movementDelayMs = 800;
constexpr int testAngles[] = {80, 100, 80, 100, 90};

Servo tester;

void setup() {
  // La prueba empieza al encender el robot, sin esperar al puerto serie.
  delay(startupDelayMs);
  ESP32PWM::allocateTimer(0);
  tester.setPeriodHertz(50);
  tester.attach(servoPin, minPulse, maxPulse);
  if (!tester.attached()) {
    return;
  }

  for (int angle : testAngles) {
    tester.write(angle);
    delay(movementDelayMs);
  }

  tester.detach();
}

void loop() {
  delay(100);
}
