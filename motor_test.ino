
const int sleepPin = 14;
const int in1 = 12;
const int in2 = 13;

void setup() {
  Serial.begin(115200);

  // Configure pins as outputs
  pinMode(sleepPin, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);

  // Start with motor stopped
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  // Enable DRV8833 motor driver
  digitalWrite(sleepPin, HIGH);
  delay(10);
}

void loop() {
  // Forward at full speed
  Serial.println("Forward");
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  delay(3000);

  // Stop
  Serial.println("Stop");
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);

  // Reverse at full speed
  Serial.println("Reverse");
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);
  delay(3000);

  // Stop
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);

  // Forward at approximately 50% duty cycle
  Serial.println("Forward 50%");
  analogWrite(in1, 128);
  analogWrite(in2, 0);
  delay(3000);

  // Stop
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);

  // Reverse at approximately 50% duty cycle
  Serial.println("Reverse 50%");
  analogWrite(in1, 0);
  analogWrite(in2, 128);
  delay(3000);

  // Stop
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);
}
