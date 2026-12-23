// Proje 2 – IMU sensöründen anlık X, Y, Z ivme verisini Bluetooth ile telefona gönderme (ESP32)
// Sensör: 10-DOF IMU (MPU9255 + BMP180), I2C üzerinden. İvme/jiroskop okuması için MPU6050 kütüphanesi kullanıldı.
// Veri formatı: "x,y,z" (bir ondalık basamak), 500 ms aralıkla.
#include <Wire.h>
#include <MPU6050.h>
#include <BluetoothSerial.h>

BluetoothSerial SerialBT;
MPU6050 mpu;

void setup() {
  Serial.begin(9600);
  SerialBT.begin("MyESP32");            // Bluetooth cihaz adı
  Wire.begin();
  mpu.initialize();
  if (mpu.testConnection()) {
    Serial.println("10-DOF IMU bağlantısı başarılı");
  } else {
    Serial.println("10-DOF IMU bağlantısı başarısız");
  }
}

void loop() {
  int16_t ax, ay, az, gx, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Verileri daha az hassas hale getirmek için daha düşük ölçek faktörü kullanma
  float axf = ax / 32768.0;
  float ayf = ay / 32768.0;
  float azf = az / 32768.0;

  float axf_rounded = round(axf * 10) / 10.0;   // Bir ondalık basamağa yuvarlama
  float ayf_rounded = round(ayf * 10) / 10.0;
  float azf_rounded = round(azf * 10) / 10.0;

  String data = String(axf_rounded, 1) + "," + String(ayf_rounded, 1) + "," + String(azf_rounded, 1);
  SerialBT.println(data);
  Serial.println(data);

  delay(500);   // Veri gönderim sıklığını azaltma (500 ms gecikme)
}
