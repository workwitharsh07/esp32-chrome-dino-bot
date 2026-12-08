// Chrome Dino Auto-Player - DARK MODE version
// ESP32 + LDR module (VCC, GND, DO) + servo.  Library: "ESP32Servo"
//
// Dark mode: dark screen, light cactus -> LDR sees a BRIGHTER spot.
// The sketch learns the background at start-up, so START THE SKETCH
// (press reset) WITH THE ROAD CLEAR.
//
// Tuning (the 3 numbers that matter):
//   JUMP_DELAY_MS  jumps too EARLY  -> increase;  too LATE -> decrease (min 0),
//                  then move the sensor further from the dino
//   PRESS_MS       longer hold = higher/longer jump
//   debounce       raise DEBOUNCE_MS if it jumps on its own (flicker)

#include <ESP32Servo.h>

const int DO_PIN         = 34;   // LDR module DO
const int SENSOR_VCC_PIN = 25;   // LDR module VCC (powered from this pin)
const int SERVO_PIN      = 27;   // servo signal

const int ANGLE_REST  = 100;     // arm up
const int ANGLE_PRESS = 70;      // arm presses spacebar
const int PRESS_MS    = 45;

const int JUMP_DELAY_MS = 0;     // wait after detecting obstacle, before pressing
const int DEBOUNCE_MS   = 5;     // obstacle must stay this long (ignores flicker)
const int COOLDOWN_MS   = 300;   // min gap between jumps
const int LEARN_MS      = 1200;  // lasting change = background flipped (night mode)
const unsigned long IDLE_RESTART_MS = 8000;  // restart after game over

Servo keyServo;
int restState;
bool differing = false, jumped = false, pressing = false, pending = false;
unsigned long diffSince = 0, lastJump = 0, pressUntil = 0, jumpAt = 0;

void pressKey() {
  keyServo.write(ANGLE_PRESS);
  pressing = true;
  pressUntil = millis() + PRESS_MS;
}

void setup() {
  Serial.begin(115200);
  pinMode(SENSOR_VCC_PIN, OUTPUT);
  digitalWrite(SENSOR_VCC_PIN, HIGH);
  pinMode(DO_PIN, INPUT);
  keyServo.setPeriodHertz(50);
  keyServo.attach(SERVO_PIN, 500, 2400);
  keyServo.write(ANGLE_REST);
  delay(2000);                          // sensor settles
  restState = digitalRead(DO_PIN);      // clear-road (dark background) state
  Serial.print("Rest state = "); Serial.println(restState);
  lastJump = millis();
}

void loop() {
  unsigned long now = millis();

  if (pressing && now >= pressUntil) {
    keyServo.write(ANGLE_REST);
    pressing = false;
  }

  // delayed jump fires here
  if (pending && now >= jumpAt && !pressing) {
    pressKey();
    lastJump = now;
    pending = false;
    Serial.println("JUMP");
  }

  int s = digitalRead(DO_PIN);

  if (s != restState) {
    if (!differing) { differing = true; diffSince = now; jumped = false; }
    if (now - diffSince >= LEARN_MS) {          // background flipped
      restState = s;
      differing = false;
      pending = false;
      Serial.println("Relearned background");
    } else if (!jumped && !pending && !pressing &&
               now - diffSince >= DEBOUNCE_MS &&
               now - lastJump >= COOLDOWN_MS) { // new obstacle
      jumped = true;
      pending = true;
      jumpAt = now + JUMP_DELAY_MS;
    }
  } else {
    differing = false;
  }

  if (!pressing && !pending && now - lastJump >= IDLE_RESTART_MS) {
    pressKey();                                  // restart after game over
    lastJump = now;
  }

  delay(1);
}
