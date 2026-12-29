# Keypad 4x4 dengan ESP32

Panduan wiring dan uji coba keypad matriks 4x4 pada ESP32.

## Diagram Wiring

![Diagram wiring keypad 4x4 ke ESP32](wiring.png)

## Komponen

- 1x ESP32 DevKit
- 1x Keypad matriks 4x4
- 8x kabel jumper

## Koneksi Pin

Urutan pin keypad dari kiri ke kanan: R1, R2, R3, R4, C1, C2, C3, C4.

| Pin Keypad | Fungsi            | Pin ESP32 |
| ---------- | ----------------- | --------- |
| R1         | Baris 1: 1 2 3 A  | GPIO 32   |
| R2         | Baris 2: 4 5 6 B  | GPIO 33   |
| R3         | Baris 3: 7 8 9 C  | GPIO 25   |
| R4         | Baris 4: \* 0 # D | GPIO 26   |
| C1         | Kolom 1: 1 4 7 \* | GPIO 27   |
| C2         | Kolom 2: 2 5 8 0  | GPIO 14   |
| C3         | Kolom 3: 3 6 9 #  | GPIO 13   |
| C4         | Kolom 4: A B C D  | GPIO 4    |

Keypad tidak memerlukan VCC, GND, atau resistor tambahan.

## Library

Pasang library **Keypad** (oleh Mark Stanley) melalui Library Manager di Arduino IDE atau Wokwi.

## Kode Uji Coba

```cpp
#include <Keypad.h>

const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

byte rowPins[ROWS] = {32, 33, 25, 26};  // R1 - R4
byte colPins[COLS] = {27, 14, 13, 4};   // C1 - C4

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

void setup() {
  Serial.begin(115200);
  Serial.println("Tekan tombol keypad...");
}

void loop() {
  char key = keypad.getKey();

  if (key) {
    Serial.print("Tombol: ");
    Serial.println(key);
  }
}
```

## Cara Menjalankan

1. Rangkai komponen sesuai tabel koneksi pin.
2. Upload kode ke ESP32, atau jalankan simulasi di Wokwi.
3. Buka Serial Monitor dengan baud rate 115200.
4. Tekan tombol pada keypad. Karakter yang ditekan akan tampil di Serial Monitor.

## Catatan Pemilihan Pin

- GPIO 34, 35, VP (36), dan VN (39) hanya bisa menjadi input dan tidak memiliki pull-up internal.
- Hindari D0-D3, CMD, dan CLK karena terhubung ke memori flash.
- GPIO 21 dan 22 dikosongkan agar bisa dipakai untuk LCD atau OLED I2C.
