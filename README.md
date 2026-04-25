# 🏭 Smart Sorting Conveyor
### Sistem Pemilah Barang Otomatis berbasis Arduino UNO
 
![Platform](https://img.shields.io/badge/Platform-Arduino%20UNO-blue)
![Simulator](https://img.shields.io/badge/Simulator-Tinkercad-orange)
![Library](https://img.shields.io/badge/Library-LiquidCrystal%20%7C%20Servo-green)
![Status](https://img.shields.io/badge/Status-Complete-brightgreen)
 
---
 
## 📌 Deskripsi Project
 
Project ini mensimulasikan conveyor pemilah barang otomatis yang dibangun menggunakan Arduino UNO. Sistem mendeteksi keberadaan barang lewat sensor ultrasonik, menggerakkan servo sebagai aktuator pemilah, dan dilengkapi sensor PIR sebagai sistem keamanan. Semua data ditampilkan secara real-time pada LCD 16x2.
 
Dibuat sebagai project UTS Mata Kuliah Mikrokontroler — disimulasikan menggunakan Tinkercad Circuits.
 
---
 
## 🔗 Link Simulasi Tinkercad
 
> [Klik di sini untuk membuka project di Tinkercad]( https://www.tinkercad.com/things/4BIXNlm9SGA-copy-of-utsmicrocontroller-tubagus-budi-s)
 
---
 
## ⚙️ Cara Kerja Sistem
 
Setiap 200ms, Arduino menjalankan siklus berikut:
 
```
Baca Potentiometer → Tentuin Threshold
        ↓
Tembak Ultrasonik → Hitung Jarak
        ↓
Cek PIR → Ada Manusia?
        ↓
Update LCD
        ↓
Ambil Keputusan:
├── PIR HIGH?             → EMERGENCY  (servo stop, LED merah kedip)
├── Jarak < Threshold?    → SORTING    (servo 90°, LED animasi)
└── Zona kosong?          → IDLE       (servo 0°, LED hijau)
```
 
Threshold jarak bisa diatur real-time lewat potentiometer (range 5–50 cm) tanpa perlu upload ulang kode.
 
---
 
## 🧰 Komponen yang Digunakan
 
| Komponen | Jumlah | Fungsi |
|----------|--------|--------|
| Arduino UNO | 1 | Mikrokontroler utama |
| HC-SR04 | 1 | Sensor jarak ultrasonik |
| PIR Sensor (Parallax) | 1 | Sensor keamanan deteksi gerak manusia |
| Servo Motor | 1 | Aktuator pemilah barang |
| Potentiometer | 1 | Pengatur threshold jarak (real-time) |
| LCD 16x2 (Paralel) | 1 | Tampilan data jarak, threshold & status |
| LED Merah | 1 | Indikator emergency |
| LED Kuning | 1 | Indikator sorting aktif |
| LED Hijau | 1 | Indikator idle / aman |
| LED Biru | 1 | Animasi sorting |
| Resistor 220Ω | 4 | Pembatas arus tiap LED |
| Breadboard | 1 | Papan rangkaian |
 
---
 
## 🔌 Wiring / Skema Pin
 
```
Arduino UNO
├── Pin 13   → HC-SR04       : TRIG
├── Pin 11   → HC-SR04       : ECHO
├── Pin 8    → PIR Sensor    : OUT
├── Pin 9    → Servo Motor   : Signal (PWM)
├── Pin 6    → LED Merah     : Anode (→ Resistor 220Ω → GND)
├── Pin 5    → LED Kuning    : Anode (→ Resistor 220Ω → GND)
├── Pin 10   → LED Hijau     : Anode (→ Resistor 220Ω → GND)
├── Pin 3    → LED Biru      : Anode (→ Resistor 220Ω → GND)
├── A0       → Potentiometer : Wiper (pin tengah)
│
└── LCD 16x2 Paralel
    ├── Pin 12  → RS
    ├── Pin 2   → EN
    ├── Pin 4   → D4
    ├── Pin 7   → D5
    ├── A1      → D6
    └── A2      → D7
 
Power Distribution:
├── 5V  → HC-SR04 VCC, PIR VCC, Servo VCC,
│         LCD pin 2 (VDD), LCD pin 15 (A/LED+),
│         Potentiometer kaki kanan
└── GND → Semua GND komponen,
          LCD pin 1 (VSS), LCD pin 3 (V0),
          LCD pin 5 (RW), LCD pin 16 (K/LED-)
```
 
---
 
## 📚 Library yang Digunakan
 
```cpp
#include <LiquidCrystal.h>   // LCD 16x2 paralel
#include <Servo.h>            // Servo motor
```
 
> **Catatan Tinkercad:** Library `LiquidCrystal_I2C` tidak dipakai karena Tinkercad tidak mendukung rendering visual LCD I2C sepenuhnya. Untuk hardware asli, bisa switch kembali ke `LiquidCrystal_I2C` dengan address `0x20`.
 
---
 
## 💻 Penjelasan Kode
 
### Inisialisasi
 
```cpp
// LCD: RS, EN, D4, D5, D6, D7
LiquidCrystal lcd(12, 2, 4, 7, A1, A2);
 
const int pinPIR    = 8;
const int pinTrig   = 13;
const int pinEcho   = 11;
const int pinServo  = 9;
const int pinPot    = A0;
const int ledRed    = 6;
const int ledYellow = 5;
const int ledGreen  = 10;
const int ledBlue   = 3;
```
 
Semua pin didefinisikan sebagai konstanta agar mudah diubah tanpa harus nyisir satu-satu ke dalam fungsi.
 
---
 
### Baca Jarak Ultrasonik
 
```cpp
digitalWrite(pinTrig, HIGH);
delayMicroseconds(10);
digitalWrite(pinTrig, LOW);
duration = pulseIn(pinEcho, HIGH, 30000);
distance = duration * 0.034 / 2;
```
 
HC-SR04 bekerja dengan menembak pulsa 10µs ke TRIG, lalu mengukur durasi echo yang balik. Angka `0.034` adalah kecepatan suara dalam satuan cm/µs, dibagi 2 karena gelombang pergi dan pulang.
 
---
 
### Threshold Dinamis via Potentiometer
 
```cpp
threshold = map(analogRead(pinPot), 0, 1023, 5, 50);
```
 
Fungsi `map()` mengkonversi nilai ADC 10-bit (0–1023) ke range jarak 5–50 cm. Ini bikin threshold bisa diatur real-time tanpa sentuh kode sama sekali.
 
---
 
### Logika Utama
 
```cpp
if (irStatus == HIGH) {
    emergencyAction();      // Prioritas tertinggi
} else if (distance > 2 && distance < threshold) {
    sortingAction();        // Barang terdeteksi
} else {
    idleAction();           // Standby
}
```
 
PIR dicek paling pertama — ini design pattern yang bener untuk sistem dengan safety requirement. Apapun kondisi sensor lain, kalau PIR aktif maka sistem langsung berhenti.
 
---
 
### Mode Operasi
 
**IDLE** — Tidak ada objek dalam jangkauan:
```cpp
void idleAction() {
  sorterServo.write(0);
  digitalWrite(ledGreen, HIGH);   // Hanya LED hijau yang nyala
  // LED lain semua LOW
}
```
 
**SORTING** — Barang masuk zona deteksi:
```cpp
void sortingAction() {
  sorterServo.write(90);          // Servo gerak 90° untuk milah barang
  // Animasi LED kuning-hijau-biru (2 siklus)
  sorterServo.write(0);           // Kembali ke posisi awal
}
```
 
**EMERGENCY** — PIR mendeteksi manusia:
```cpp
void emergencyAction() {
  sorterServo.write(0);           // Servo berhenti langsung
  // LED merah kedip sebagai alarm visual
}
```
 
---
 
### Tampilan LCD Real-time
 
```
Baris 1:  D:15cm   T:30cm
Baris 2:  STATUS: SAFE
```
 
```cpp
void updateLCD(int safety) {
  lcd.setCursor(0, 0);
  lcd.print("D:"); lcd.print(distance); lcd.print("cm ");
  lcd.setCursor(8, 0);
  lcd.print("T:"); lcd.print(threshold); lcd.print("cm  ");
 
  lcd.setCursor(0, 1);
  if (safety == HIGH) {
    lcd.print("STATUS: DANGER  ");
  } else {
    lcd.print("STATUS: SAFE    ");
  }
}
```
 
Padding spasi di akhir string (`"cm  "`, `"SAFE    "`) penting untuk menghapus karakter lama saat nilai berubah, tanpa harus `lcd.clear()` setiap loop yang bikin LCD flickering.
 
---
 
## 📊 Tabel Pengujian
 
| Kondisi | PIR | Jarak | Threshold | Output | LCD |
|---------|-----|-------|-----------|--------|-----|
| Zona kosong | LOW | > threshold | 50cm | LED Hijau, servo diam | STATUS: SAFE |
| Barang terdeteksi | LOW | < threshold | 50cm | Servo 90° → 0°, LED animasi | STATUS: SAFE |
| Manusia terdeteksi | HIGH | bebas | bebas | Servo stop, LED merah kedip | STATUS: DANGER |
 
---
 
## 🐛 Known Issues (Tinkercad)
 
| Issue | Penjelasan |
|-------|-----------|
| LCD visual "meledak" | Visual glitch Tinkercad saat V0 = 0V. Tidak mempengaruhi fungsi. Normal di hardware asli. |
| LCD I2C tidak render | Tinkercad tidak support penuh `LiquidCrystal_I2C`. Solusi: pakai LCD paralel untuk simulasi. |
 
---
 
## 📁 Struktur File
 
```
smart-sorting-conveyor/
├── README.md
└── smart_sorting_conveyor.ino
```
 
---
 
## 👤 Author
 
**Tubagus Budi S**
Mata Kuliah Mikrokontroler — Teknik Informatika — Universitas Teknologi Bandung
 
---
 
*Simulasi menggunakan Tinkercad Circuits — Arduino UNO*
