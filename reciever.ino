
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

// DRV8833 connections
const int sleepPin = 14;

// Motor A (left)
const int in1 = 12;
const int in2 = 13;

// Motor B (right)
const int in3 = 25;
const int in4 = 26;

// Received data
struct ControlData {
  char command;
};

volatile char receivedCommand = 'S';
volatile unsigned long lastReceived = 0;

char previousCommand = 'S';

// Function called when ESP-NOW receives data
void onReceive(const esp_now_recv_info_t *info,
               const uint8_t *incomingData,
               int len) {

  if (len != sizeof(ControlData)) {
    return;
  }

  ControlData data;
  memcpy(&data, incomingData, sizeof(data));

  char cmd = data.command;

  // Accept only recognized commands
  if (cmd != 'F' && cmd != 'B' &&
      cmd != 'L' && cmd != 'R' &&
      cmd != 'S') {
    return;
  }

  receivedCommand = cmd;
  lastReceived = millis();
}

// Control both motors
void driveMotors(char command) {

  switch (command) {

    case 'F': // Forward
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      break;

    case 'B': // Backward
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      break;

    case 'L': // Left
      digitalWrite(in1, LOW);
      digitalWrite(in2, HIGH);
      digitalWrite(in3, HIGH);
      digitalWrite(in4, LOW);
      break;

    case 'R': // Right
      digitalWrite(in1, HIGH);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, HIGH);
      break;

    default: // Stop
      digitalWrite(in1, LOW);
      digitalWrite(in2, LOW);
      digitalWrite(in3, LOW);
      digitalWrite(in4, LOW);
      break;
  }
}

void setup() {
  Serial.begin(115200);

  // Configure motor pins
  pinMode(sleepPin, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);

  // Motors initially stopped
  driveMotors('S');

  // Enable motor driver
  digitalWrite(sleepPin, HIGH);
  delay(10);

  // Initialize Wi-Fi
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    while (true) delay(1000);
  }

  esp_now_register_recv_cb(onReceive);

  Serial.println("Receiver ready");
}

void loop() {

  char command = receivedCommand;

  // Stop if connection is lost for 500 ms
  if (millis() - lastReceived > 500) {
    command = 'S';
  }

  // Only update when command changes
  if (command != previousCommand) {

    driveMotors(command);

    Serial.print("Executing: ");
    Serial.println(command);

    previousCommand = command;
  }

  delay(10);
}
