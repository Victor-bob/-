#define ENA 5
#define IN1 8
#define IN2 9
#define ENB 6
#define IN3 10
#define IN4 11
#define SERVO_PIN 13
#define ENC 3
#define IN5 4
#define IN6 7

int time = 300;
int speedMotor = 140;
int speedWinch = 125;

#include <Servo.h>

Servo myservo;

int joystickX = 512;
int joystickY = 512;

void setup() {
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENC, OUTPUT);
  pinMode(IN5, OUTPUT);
  pinMode(IN6, OUTPUT);
  Serial.begin(9600);
  pinMode(SERVO_PIN, OUTPUT);
  myservo.attach(SERVO_PIN);
  initCamera();
}

void initCamera() {
  Serial.println("Камера инициализирована");
}

void lt() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedMotor - 40);
  analogWrite(ENB, speedMotor - 40);
}

void rt() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedMotor - 40);
  analogWrite(ENB, speedMotor - 40 );
}

void bk() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void fd() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, speedMotor);
  analogWrite(ENB, speedMotor);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

void closeClaw(){
  myservo.write(105);
}

void openClaw(){
  myservo.write(130);
}

void upWinch(){
  digitalWrite(IN5, HIGH);
  digitalWrite(IN6, LOW);
  analogWrite(ENC, speedWinch + 20);
  delay(time);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, LOW);
  analogWrite(ENC, 0);
}

void downWinch(){
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, HIGH);
  analogWrite(ENC, speedWinch - 25);
  delay(time);
  digitalWrite(IN5, LOW);
  digitalWrite(IN6, LOW);
  analogWrite(ENC, 0);
}

void readBluetooth() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();
    int commaIndex = input.indexOf(',');
    if (commaIndex != -1) {
      joystickX = input.substring(0, commaIndex).toInt();
      joystickY = input.substring(commaIndex + 1).toInt();
    }
  }
}

void loop() {
  readBluetooth();
  if (joystickY > 612) {
    lt();
  } else if (joystickY < 412) {
    rt();
  } else if (joystickX > 612) {
    fd();
  } else if (joystickX < 412) {
    bk();
  } else {
    stopMotors();
  }
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    switch(cmd) {
      case 'O':
        openClaw();
        break;
      case 'C':
        closeClaw();
        break;
      case 'U':
        upWinch();
        break;
      case 'D':
        downWinch();
        break;
    }
  }
  sendVideoFrame();
}

void sendVideoFrame() {
  Serial.println("FRM");
}