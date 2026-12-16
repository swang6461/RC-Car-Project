
#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

// Broadcast address: sends to nearby ESP32 receivers
uint8_t receiverAddress[] = {
  0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF
};

void setup() {
  Serial.begin(115200);

  // Initialize Wi-Fi for ESP-NOW
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  // Initialize ESP-NOW
  if (esp_now_init() != ESP_OK) {
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  // Register broadcast peer
  esp_now_peer_info_t peerInfo = {};
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 1;
  peerInfo.ifidx = WIFI_IF_STA;
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }

  Serial.println("Transmitter ready");
}

void loop() {
  const char message[] = "Hello from controller";

  esp_err_t result = esp_now_send(
    receiverAddress,
    (uint8_t *)message,
    sizeof(message)
  );

  if (result == ESP_OK) {
    Serial.println("Message queued for sending");
  } else {
    Serial.println("Send error");
  }

  delay(1000);
}
