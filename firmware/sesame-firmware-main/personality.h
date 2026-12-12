#pragma once

#include "movement-sequences.h"

// The main sketch supplies the OLED and the calibrated, immediate servo write.
extern int motorCurrentDelay;
extern void writeServo(uint8_t channel, int angle);
extern void drawPersonality(int gaze, int eyeHeight, int mouthRadius);
extern void restoreFace();

class PersonalityMode {
 public:
  // The simulator can compress the waits without speeding up the servos.
  explicit PersonalityMode(uint32_t secondMs = 1000) : second(secondMs) {}

  bool enabled = false;
  bool active() const { return gesture != Quiet; }
  bool asleep() const { return gesture == Sleep; }

  void input(uint32_t now) {
    since = now;
    next = 0;
    if (active()) {
      if (asleep()) Serial.println(F("Personality: awake"));
      gesture = Quiet;
      restoreFace();
    }
  }

  // Track only normal commands. A manual adjustment always owns its servo.
  void commanded(uint8_t channel, int angle) {
    const uint8_t stand[] = {135, 45, 45, 135, 0, 180, 0, 180};
    if (angle == stand[channel]) standing |= (1u << channel);
    else standing &= ~(1u << channel);
    if (channel >= R4) bent[channel - R4] = 0;
  }

  // Called outside HTTP handlers, before dispatching a new command.
  void release() {
    if (active()) return;
    for (uint8_t i = 0; i < 4; ++i) {
      if (bent[i]) {
        bent[i] = 0;
        setServoAngle(R4 + i, kneeAngle(i, 0));
      }
    }
  }

  void tick(uint32_t now) {
    if (!enabled) return;
    const uint16_t at[] = {10, 30, 60, 180, 300};
    if (!active()) {
      if (now - since < at[next] * second) return;
      gesture = static_cast<Gesture>(++next);
      started = now;
      side = random(2) ? 1 : -1;
      frame = 255;
      const char* names[] = {"look", "shift", "stretch", "yawn", "sleep"};
      Serial.print(F("Personality: "));
      Serial.println(names[next - 1]);
    }

    // One frame every 100 ms. Sleeping holds a single pose until input.
    uint32_t elapsed = (now - started) / 100;
    const uint8_t duration[] = {0, 18, 19, 28, 26, 16};
    if (elapsed >= duration[gesture]) {
      if (!asleep()) {
        gesture = Quiet;
        restoreFace();
        return;
      }
      elapsed = duration[Sleep] - 1;
    }
    if (frame != elapsed) {
      frame = elapsed;
      render();
    }

    // Never swing a hip or change the pose of a resting or manually set robot.
    if (standing != 0xff || now - lastWrite < uint32_t(max(1, motorCurrentDelay))) return;
    for (uint8_t n = 0; n < 4; ++n) {
      const uint8_t i = (cursor + n) % 4;
      if (bent[i] == target[i]) continue;
      bent[i] = target[i];
      writeServo(R4 + i, kneeAngle(i, bent[i]));
      lastWrite = now;
      cursor = (i + 1) % 4;
      break;
    }
  }

 private:
  enum Gesture : uint8_t { Quiet, Look, Shift, Stretch, Yawn, Sleep };
  Gesture gesture = Quiet;
  const uint32_t second;
  uint32_t since = 0, started = 0, lastWrite = 0;
  uint8_t next = 0, frame = 0, standing = 0, cursor = 0;
  int side = 1;
  uint8_t bent[4] = {}, target[4] = {};

  static int kneeAngle(uint8_t i, int bend) {
    return (i == 1 || i == 3) ? 180 - bend : bend;
  }

  // Ramp up, hold, then ease back to standing.
  int pulse(int end, int ramp, int peak) const {
    return peak * min(ramp, min(int(frame), end - int(frame))) / ramp;
  }

  void render() {
    int gaze = 0, eyes = 23, mouth = 0;
    int front = 0, rear = 0, left = 0, right = 0;
    switch (gesture) {
      case Look:
        gaze = side * (frame < 7 ? 12 : frame < 9 ? 0 : frame < 16 ? -12 : 0);
        break;
      case Shift:
        gaze = side * pulse(18, 6, 8);
        if (side > 0) right = pulse(18, 6, 7);
        else left = pulse(18, 6, 7);
        break;
      case Stretch:
        front = pulse(27, 9, 14);
        rear = pulse(27, 9, 3);
        eyes -= pulse(27, 9, 16);
        break;
      case Yawn:
        front = rear = pulse(25, 8, 6);
        eyes -= pulse(25, 8, 20);
        mouth = pulse(25, 10, 10);
        break;
      case Sleep:
        front = rear = frame;
        eyes = frame == 15 ? 0 : 23 - frame * 20 / 15;
        break;
      default: break;
    }
    // R4, R3, L3, L4 in the firmware's channel order.
    target[0] = rear + right;
    target[1] = front + right;
    target[2] = front + left;
    target[3] = rear + left;
    drawPersonality(gaze, eyes, mouth);
  }
};
