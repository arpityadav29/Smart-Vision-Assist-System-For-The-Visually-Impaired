/*
 * Smart Vision Assist System for the Visually Impaired
 * Hardware: Arduino UNO, Ultrasonic Sensor (HC-SR04), Buzzer
 * Description: Detects obstacles in the user's path using an ultrasonic
 * sensor and provides real-time audio (buzzer) feedback with varying
 * beep frequency based on obstacle distance, helping visually impaired
 * users navigate safely.
 */

const int TRIG_PIN = 9;
const int ECHO_PIN = 10;
const int BUZZER_PIN = 6;

const int SAFE_DISTANCE_CM = 100;   // No obstacle warning beyond this
const int DANGER_DISTANCE_CM = 20;  // Continuous alert below this

void setup() {
  Serial.begin(9600);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
}

long getDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout
  long distance = duration * 0.034 / 2; // Speed of sound = 340 m/s
  return distance;
}

void loop() {
  long distance = getDistanceCM();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance <= 0 || distance > SAFE_DISTANCE_CM) {
    // No obstacle nearby
    noTone(BUZZER_PIN);
  } else if (distance <= DANGER_DISTANCE_CM) {
    // Very close obstacle -> continuous tone
    tone(BUZZER_PIN, 1000);
  } else {
    // Obstacle within warning range -> beep rate increases as distance decreases
    tone(BUZZER_PIN, 1000);
    delay(map(distance, DANGER_DISTANCE_CM, SAFE_DISTANCE_CM, 50, 400));
    noTone(BUZZER_PIN);
    delay(map(distance, DANGER_DISTANCE_CM, SAFE_DISTANCE_CM, 50, 400));
  }

  delay(50);
}
