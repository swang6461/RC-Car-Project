#include <Servo.h>

const byte ENABLE = 5;
const byte DIRA = 3;
const byte DIRB = 4;

const byte SWpin = 2;

const byte  Xpin = A0;
const byte Ypin = A1;

const byte steps = 1;
const byte role = 12;

Servo myServo;

void setup() {
  // put your setup code here, to run once:
  pinMode(ENABLE, OUTPUT);
  pinMode(DIRA, OUTPUT);
  pinMode(DIRB, OUTPUT);

  myServo.attach(9);

  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
  int x = analogRead(Xpin);
  int y = analogRead(Ypin);
  Serial.println(x);


  // turning motor
  if(x > 600){
    Serial.println("CW");
    digitalWrite(ENABLE, 225);
    delay(200);
    digitalWrite(ENABLE, 180);
    digitalWrite(DIRA, HIGH);
    digitalWrite(DIRB, LOW);
  }
  else if(x < 400){
    Serial.println("CCW");
    digitalWrite(ENABLE, 225);
    delay(200);
    digitalWrite(ENABLE, 180);
    digitalWrite(DIRA, LOW);
    digitalWrite(DIRB, HIGH);
  }
  else{
    Serial.println("OFF");
    digitalWrite(ENABLE, LOW);
  }
  
  //turning servo
  if(y > 600){
    myServo.write(180);
  }
  else if(y < 400){
    myServo.write(0);
  }
  else{
    myServo.write(90);
  }
  delay(500);
}
