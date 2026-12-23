# ESP32 + Bluetooth + Mobil Uygulama Projeleri

ESP32 ile Bluetooth Classic üzerinden haberleşen, MIT App Inventor ile geliştirilmiş üç Android uygulaması. Projeler, **Nucleo Ar-Ge Yazılım Donanım Ltd. Şti.**'deki zorunlu stajım sırasında (16 Temmuz – 12 Ağustos 2024) geliştirildi.

> *English summary:* Three ESP32 + Bluetooth Classic projects with Android apps built in MIT App Inventor: a Bluetooth counter, real-time X/Y/Z acceleration from an IMU sensor, and a live 3-axis graph of vibration data parsed from JSON. Developed during my internship at Nucleo R&D (Jul–Aug 2024).

## Kullanılan araçlar ve donanım

| | |
|---|---|
| Geliştirme kartı | ESP32-WROOM-32 (Bluetooth Classic) |
| Sensör | 10-DOF IMU (MPU9255 + BMP180), I2C |
| Gömülü yazılım | Arduino IDE (C/C++), `BluetoothSerial` |
| Mobil uygulama | MIT App Inventor (blok tabanlı), MIT AI2 Companion ile test |
| Test | Serial Bluetooth Terminal |

## Proje 1 – Bluetooth ile manuel sayaç

ESP32, "MyESP32" adıyla bağlanılabilir bir Bluetooth cihazı olarak çalışır. Mobil uygulamada Bluetooth listesinden cihaz seçilir. **SAY** butonuna her basıldığında uygulama ESP32'ye `i` karakteri gönderir; ESP32 sayacı 1 artırır ve güncel değeri geri gönderir, uygulama da ekranda gösterir. Komut tabanlı basit bir haberleşme örneği.

Kod: [`arduino/01_bluetooth_sayac`](arduino/01_bluetooth_sayac/01_bluetooth_sayac.ino)

| Arayüz | App Inventor blokları |
|---|---|
| ![](gorseller/p1_arayuz.png) | ![](gorseller/p1_bloklar.png) |

## Proje 2 – IMU sensöründen anlık X, Y, Z ivme verisi

ESP32'ye I2C ile 10-DOF IMU sensörü bağlandı. İvme verileri ölçeklenip bir ondalık basamağa yuvarlanarak `x,y,z` formatında 500 ms aralıkla Bluetooth üzerinden telefona gönderilir. Uygulama bir **Clock** bileşeniyle gelen veriyi periyodik okuyup X, Y, Z değerlerini anlık gösterir.

Kod: [`arduino/02_imu_bluetooth`](arduino/02_imu_bluetooth/02_imu_bluetooth.ino)

![Test](gorseller/p2_test.png)

| Arayüz | App Inventor blokları |
|---|---|
| ![](gorseller/p2_arayuz.png) | ![](gorseller/p2_bloklar.png) |

## Proje 3 – Titreşim verisinin JSON ile ayrıştırılıp dinamik grafikte gösterilmesi

Firmanın geliştirdiği üç eksenli kablosuz titreşim sensörü (ESP32 tabanlı) Bluetooth üzerinden JSON formatında veri gönderir. Bu projede yalnız **mobil uygulama** geliştirildi:

- Gelen JSON metni App Inventor'ın **Web** bileşeniyle (`JsonTextDecode`) ayrıştırıldı.
- Verilerden yalnız cihaz adresi ve `Xrms`, `Yrms`, `Zrms` değerleri kullanıldı.
- X, Y, Z değerleri üç farklı renkte **dinamik bir grafikte** çizildi, son değerler grafiğin altında gösterildi.

Örnek veri yapısı (değerler temsilidir):

```json
{"MACAddr": "XX:XX:XX:XX:XX:XX", "Xrms": 2912328.25, "Yrms": 3090155.50, "Zrms": 1505882.00}
```

| Arayüz | App Inventor blokları |
|---|---|
| ![](gorseller/p3_arayuz.png) | ![](gorseller/p3_bloklar_1.png) ![](gorseller/p3_bloklar_2.png) |

## Ne öğrendim?

- ESP32 ile Bluetooth Classic haberleşmesi ve komut tabanlı veri alışverişi
- I2C ile sensör okuma, veriyi ölçekleyip anlamlı formatta gönderme
- Sıfırdan mobil uygulama geliştirme: arayüz tasarımı ve blok tabanlı programlama
- JSON verisini ayrıştırma ve gerçek zamanlı grafik çizimi

## Notlar

- Proje 2'de kullanılan IMU modülü MPU9255 içerir; ivme ve jiroskop okuması için MPU6050 kütüphanesi kullanıldı.
- Proje 3'te sensör ve veri firmaya aittir, bu yüzden depoda sensörün ham verisi paylaşılmamıştır.

---
**Kaan Kırmızı** – Elektrik-Elektronik Mühendisi
Diğer projelerim: [stm32-yangin-alarm](https://github.com/kaankrmz0/stm32-yangin-alarm) · [cip-anten-tasarimi](https://github.com/kaankrmz0/cip-anten-tasarimi)
