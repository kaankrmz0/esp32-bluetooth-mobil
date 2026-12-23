// Proje 1 – Bluetooth ile manuel sayaç (ESP32)
// Telefondaki MIT App Inventor uygulaması "SAY" butonuna her basıldığında 'i' karakteri gönderir.
// ESP32 sayacı 1 artırır ve güncel değeri Bluetooth üzerinden geri gönderir.
#include "BluetoothSerial.h"

BluetoothSerial SerialBT;
int counter = 0;

void setup() {
  Serial.begin(115200);                 // Başlatma
  SerialBT.begin("MyESP32");            // Bluetooth cihaz adı
  Serial.println("Cihaz başlatıldı, bağlanılabilir.");
}

void loop() {
  if (SerialBT.available()) {
    char receivedChar = SerialBT.read();
    if (receivedChar == 'i') {
      counter++;
      SerialBT.println(counter);
    }
  }
}
