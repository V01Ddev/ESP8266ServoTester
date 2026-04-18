/*
 * ESP8266 Servo Tester
 * Sweeps a servo at 3 different speeds, then centers it.
 * Servo signal pin: D5 (GPIO14)
 */

#include <Servo.h>

Servo myServo;

const int SERVO_PIN = D5;   // GPIO14 on ESP8266

// Servo angle limits and center
const int SERVO_MIN   =   0;
const int SERVO_MAX   = 180;
const int SERVO_CENTER = 90;

// Sweep delay values (ms between each 1° step)
const int SPEED_SLOW   = 20;   // ~3.6 s per sweep
const int SPEED_MEDIUM = 10;   // ~1.8 s per sweep
const int SPEED_FAST   =  3;   //  ~0.5 s per sweep


// Sweep from 'startAngle' to 'endAngle' one degree at a time
void sweep(int startAngle, int endAngle, int stepDelay) {
  int step = (endAngle > startAngle) ? 1 : -1;

  for (int angle = startAngle; angle != endAngle + step; angle += step) {
    myServo.write(angle);
    delay(stepDelay);
    yield();            // Keep the ESP8266 watchdog happy
  }
}


// Run a full back-and-forth sweep at a given speed
void fullSweep(int stepDelay, const char* label) {
  Serial.print("Sweeping: ");
  Serial.println(label);

  sweep(SERVO_MIN, SERVO_MAX, stepDelay);
  sweep(SERVO_MAX, SERVO_MIN, stepDelay);
}


void setup() {
  Serial.begin(115200);
  delay(200);

  myServo.attach(SERVO_PIN);

  // Start at center
  myServo.write(SERVO_CENTER);
  delay(500);

  Serial.println("\n=== ESP8266 Servo Tester ===");
}

void loop() {
  // Slow sweep
  fullSweep(SPEED_SLOW, "SLOW");
  delay(500);

  // Medium sweep
  fullSweep(SPEED_MEDIUM, "MEDIUM");
  delay(500);

  // Fast sweep
  fullSweep(SPEED_FAST, "FAST");
  delay(500);

  // Center & pause
  Serial.println("Centering servo, pausing for 2s");
  myServo.write(SERVO_CENTER);
  delay(2000);

  Serial.println("--- Cycle complete, restarting in 2s ---\n");
  delay(2000);
}
