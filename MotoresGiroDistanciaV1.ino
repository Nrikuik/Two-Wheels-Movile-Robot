// Robot control program for a differential-drive robot.
// Controls forward/backward movement, turning, and distance tracking via encoders.

// ---------------- MOTOR PINS ----------------
const int IN1 = 13;   // Motor 1 direction
const int IN3 = 12;   // Motor 2 direction
const int EN1 = 6;    // Motor 1 PWM
const int EN2 = 5;    // Motor 2 PWM

// ---------------- ENCODER PINS ----------------
const int ENC1 = 2;   // Encoder 1 input
const int ENC2 = 3;   // Encoder 2 input

// ---------------- MOTOR PARAMETERS ----------------
const int speedT = 150;   // Turning speed (PWM)
int PWM1 = 100;           // Motor 1 PWM
int PWM2 = 190;           // Motor 2 PWM

// ---------------- ENCODER COUNTERS ----------------
volatile long count1 = 0;
volatile long count2 = 0;

// Interrupt service routines: count encoder pulses
void ISR_encoder1() { count1++; }
void ISR_encoder2() { count2++; }

void setup() {
  // Motor pins
  pinMode(IN1, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(EN1, OUTPUT);
  pinMode(EN2, OUTPUT);

  // Encoder pins
  pinMode(ENC1, INPUT_PULLUP);
  pinMode(ENC2, INPUT_PULLUP);

  // Attach interrupts for encoders
  attachInterrupt(digitalPinToInterrupt(ENC1), ISR_encoder1, RISING);
  attachInterrupt(digitalPinToInterrupt(ENC2), ISR_encoder2, RISING);

  Serial.begin(9600);
  Serial.println("Ready for commands: MV 10,90 or detener");
}

void loop() {
  if (Serial.available()) {
    String option = Serial.readStringUntil('\n');
    option.trim();

    if (option.startsWith("MV")) {
      int coma = option.indexOf(',');
      float distancia = option.substring(2, coma).toFloat();
      float grados = option.substring(coma + 1).toFloat();

      Serial.print("Distance (cm): "); Serial.println(distancia);
      Serial.print("Degrees: "); Serial.println(grados);

      if (grados != 0)  girar(grados);
      if (distancia != 0) avanzar(distancia);
    } 
    else if (option.equals("detener")) {
      stopMotors();
    }
    else if (option.equals("calibrar")) {
      calibratePWM();
    }
  }
}

// ---------------- MOVEMENT FUNCTIONS ----------------

// Moves the robot forward/backward a given distance in cm.
// 53 encoder pulses per centimeter (adjust according to wheel size and motors).
void avanzar(float cm) {
  long target = abs(cm) * 53;
  count1 = count2 = 0;

  if (cm > 0) moveFront();
  else        moveBack();

  while (count1 < target && count2 < target) {
    Serial.println("Advancing...");
  }

  stopMotors();
}

// Turns the robot a given number of degrees.
// Approx. 5.5 encoder pulses per degree (adjust as needed).
void girar(float grados) {
  long target = abs(grados) * 5.5;
  count1 = count2 = 0;

  if (grados > 0) turnLeft();
  else            turnRight();

  while (count1 < target && count2 < target) {
    Serial.println("Turning...");
  }

  stopMotors();
}

// ---------------- PWM CALIBRATION ----------------
// Attempts to balance both motors so each produces similar encoder counts.
void calibratePWM() {
  do {
    count1 = count2 = 0;

    moveFront();
    delay(100);
    stopMotors();

    int dif = abs(PWM1 - PWM2) / 2;

    if (count1 < count2) {
      PWM1 -= dif;
      PWM2 += dif;
    } 
    else if (count1 > count2) {
      PWM1 += dif;
      PWM2 -= dif;
    }

  } while (abs(count1 - count2) < 2);
}

// ---------------- MOTOR CONTROL ----------------

void moveFront() {
  digitalWrite(IN1, LOW);
  analogWrite(EN1, PWM1);

  digitalWrite(IN3, LOW);
  analogWrite(EN2, PWM2);

  Serial.println("Moving forward...");
}

void moveBack() {
  digitalWrite(IN1, HIGH);
  analogWrite(EN1, PWM1);

  digitalWrite(IN3, HIGH);
  analogWrite(EN2, PWM2);

  Serial.println("Moving backward...");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  analogWrite(EN1, speedT);

  digitalWrite(IN3, LOW);
  analogWrite(EN2, speedT);

  Serial.println("Turning right...");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  analogWrite(EN1, speedT);

  digitalWrite(IN3, HIGH);
  analogWrite(EN2, speedT);

  Serial.println("Turning left...");
}

void stopMotors() {
  digitalWrite(EN1, LOW);
  digitalWrite(EN2, LOW);
  Serial.println("Stopped.");
}
