
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

// Broadcast MAC address
uint8_t receiverAddress[] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

// Data structure to send
struct ControlData {
  char command;
};

ControlData data;

// Joystick Pins
const int SW_pin = 25;
const int X_pin = 32;
const int Y_pin = 33;

void setup() {
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    while (true) delay(1000);
  }

  // Register receiver
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 1;
  peerInfo.ifidx = WIFI_IF_STA;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    while (true) delay(1000);
  }

  // Start stopped
  data.command = 'S';

  Serial.println("Transmitter ready");
  Serial.println("Enter F, B, L, R, or S");

  // Joystick Initialization
  pinMode(SW_pin, INPUT_PULLUP);
}

void loop() {
  int x = analogRead(X_pin);
  int y = analogRead(Y_pin);

Serial.print("X-axis: ");
Serial.println(x);

Serial.print("Y-axis: ");
Serial.println(y);

  if (x > 2170 && y < 2190 && y > 1490) {
    data.command = 'F';
  }
  else if (x < 1470 && y < 2190 && y > 1490) {
    data.command = 'B';
  }
  else if (y > 2190 && x < 2170 && x > 1470) {
    data.command = 'R';
  }
  else if (y < 1490 && x < 2170 && x > 1470) {
    data.command = 'L';
  }
  else {
    data.command = 'S';
  }

  Serial.print("Selected command: ");
  Serial.println(data.command);


  // Send the current command
  esp_err_t result = esp_now_send(
    receiverAddress,
    (uint8_t *)&data,
    sizeof(data)
  );

  if (result != ESP_OK) {
    Serial.println("Error queuing command");
  }

  delay(100);
}
