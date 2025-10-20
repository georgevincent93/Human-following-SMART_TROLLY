// Motor Pins
#define EN 4     // Motor A PWM
#define EN2 5    // Motor B PWM
#define IN1 2
#define IN2 12
#define IN3 14
#define IN4 27

// Ultrasonic Pins
const int TRIG_PIN1 = 26;
const int ECHO_PIN1 = 25;
const int TRIG_PIN2 = 32;
const int ECHO_PIN2 = 33;

void setup() {
  Serial.begin(115200);

  // Motor direction pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Ultrasonic pins
  pinMode(TRIG_PIN1, OUTPUT);
  pinMode(TRIG_PIN2, OUTPUT);
  pinMode(ECHO_PIN1, INPUT);
  pinMode(ECHO_PIN2, INPUT);

  // Setup PWM channels for ESP32
  ledcSetup(0, 5000, 8);  // Channel 0 for Motor A
  ledcAttachPin(EN, 0);

  ledcSetup(1, 5000, 8);  // Channel 1 for Motor B
  ledcAttachPin(EN2, 1);
}

// Move both motors forward
void motorForward(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  ledcWrite(0, speed);  // Motor A speed
  ledcWrite(1, speed);  // Motor B speed
}

// Move both motors backward
void motorBackward(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

// Turn left (Motor A backward, Motor B forward)
void motorLeft(int speed) {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

// Turn right (Motor A forward, Motor B backward)
void motorRight(int speed) {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  ledcWrite(0, speed);
  ledcWrite(1, speed);
}

// Stop both motors
void motorStop() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  ledcWrite(0, 0);
  ledcWrite(1, 0);
}

void loop() {
  // --- Read Ultrasonic Sensor 1 ---
  digitalWrite(TRIG_PIN1, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN1, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN1, LOW);
  long duration1 = pulseIn(ECHO_PIN1, HIGH);
  float distance1 = duration1 * 0.034 / 2;

  Serial.print("Distance 1: ");
  Serial.print(distance1);
  Serial.println(" cm");

  delay(100);

  // --- Read Ultrasonic Sensor 2 ---
  digitalWrite(TRIG_PIN2, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN2, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN2, LOW);
  long duration2 = pulseIn(ECHO_PIN2, HIGH);
  float distance2 = duration2 * 0.034 / 2;

  Serial.print("Distance 2: ");
  Serial.print(distance2);
  Serial.println(" cm");

  delay(100);

  // --- Obstacle avoidance logic ---
  if ((distance1 < 90 || distance2 < 90) && (distance1>25 && distance2>25)) {
    if (distance1 < 90 && distance2 > 90) {
      motorLeft(255);
      delay(100);
    } else if (distance1 < 90 && distance2 < 90) {
      motorForward(255);
      delay(100);
    } else if (distance1 > 90 && distance2 < 90) {
      motorRight(255);
      delay(100);
    }
  } else {
    motorStop();
    delay(100);
  }
}
