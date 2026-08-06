#include <Servo.h>

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int SERVO_PIN = 6;

const int DETECT_DISTANCE = 20;

const int CLOSED_ANGLE = 45;
const int OPEN_ANGLE = 135;

Servo gateServo;
bool waitingForHandRemoval = false;

long readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.034 / 2;
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Servo stays inactive at startup
}

void loop() {
  long distance = readDistance();
  bool handDetected =
      distance > 0 && distance <= DETECT_DISTANCE;

  if (handDetected && !waitingForHandRemoval) {
    gateServo.attach(SERVO_PIN);

    // Open gate
    gateServo.write(OPEN_ANGLE);
    delay(1000);

    // Stay open for 3 seconds
    delay(3000);

    // Close gate by moving back the same distance
    gateServo.write(CLOSED_ANGLE);
    delay(1000);

    gateServo.detach();

    waitingForHandRemoval = true;
  }

  // Do not trigger again until the hand is removed
  if (!handDetected && waitingForHandRemoval) {
    waitingForHandRemoval = false;
  }

  delay(100);
}
