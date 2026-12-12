#include <Arduino.h>
#include <ESP32Servo.h>

// LOLIN S2 Mini, cableado manual del Sesame.
constexpr int servoPins[] = {1, 2, 4, 6, 8, 10, 13, 14};
constexpr const char* servoNames[] = {"R1", "R2", "L1", "L2", "R4", "R3", "L3", "L4"};
constexpr int minPulse = 732;
constexpr int maxPulse = 2929;
constexpr int minTestAngle = 75;
constexpr int maxTestAngle = 105;
constexpr unsigned long holdTimeMs = 1500;c:\Users\elitr\Dev\Proyectos\Electronica\Sesame\sesame-robot\software

Servo tester;
unsigned long testStartedAt = 0;

int parseAngle(const String& value) {
  if (value.length() < 2 || value.length() > 3) {
    return -1;
  }
  for (unsigned int i = 0; i < value.length(); ++i) {
    if (value[i] < '0' || value[i] > '9') {
      return -1;
    }
  }
  return value.toInt();
}

void stopTest() {
  if (tester.attached()) {
    tester.detach();
  }
  Serial.println("PWM desactivado.");
}

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(50);
  ESP32PWM::allocateTimer(0);
}

void loop() {
  if (tester.attached() && millis() - testStartedAt >= holdTimeMs) {
    stopTest();
  }

  if (!Serial.available()) {
    return;
  }

  String input = Serial.readStringUntil('\n');
  input.trim();
  if (input.length() == 0) {
    return;
  }
  if (input.equalsIgnoreCase("stop")) {
    stopTest();
    return;
  }

  const int comma = input.indexOf(',');
  const int motorCount = sizeof(servoPins) / sizeof(servoPins[0]);
  const int id = input[0] - '0';
  if (comma != 1 || id < 0 || id >= motorCount) {
    Serial.println("Usa motor,angulo (p. ej. 0,90) o stop. Motores: 0-7.");
    return;
  }

  String angleText = input.substring(comma + 1);
  angleText.trim();
  const int angle = parseAngle(angleText);
  if (angle < minTestAngle || angle > maxTestAngle) {
    Serial.println("Usa un angulo entero entre 75 y 105 grados.");
    return;
  }

  // Un solo canal PWM, incluso si llega otro comando antes de acabar la prueba.
  if (tester.attached()) {
    tester.detach();
  }
  tester.setPeriodHertz(50);
  tester.attach(servoPins[id], minPulse, maxPulse);
  if (!tester.attached()) {
    Serial.println("No se pudo activar el PWM.");
    return;
  }

  tester.write(angle);
  testStartedAt = millis();
  Serial.printf("Motor %d (%s, GPIO %d) -> %d grados durante 1,5 s.\n",
                id, servoNames[id], servoPins[id], angle);
}
