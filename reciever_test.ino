#include <WiFi.h>
#include <esp_now.h>
#include <esp_wifi.h>

void onReceive(const esp_now_recv_info_t *info, const uint8_t *data, int len){
  char message[64];

  if (len <= 0 || len >= sizeof(message)){
    return;
  }
  memcpy(message, data, len);
  message[len] = '\0';

  Serial.print("Received: ");
  Serial.println(message);
}


void setup() {
  // put your setup code here, to run once:
  Serial.begin(115200);

  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  esp_wifi_set_channel(1, WIFI_SECOND_CHAN_NONE);

  if(esp_now_init() != ESP_OK){
    Serial.println("ESP-NOW initialization failed");
    return;
  }

  esp_now_register_recv_cb(onReceive);
  Serial.println("Receiver ready");

}

void loop() {
  // put your main code here, to run repeatedly:

}
