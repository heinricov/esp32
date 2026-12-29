# ESP32 + Keypad 4x4 + OLED I2C

Tombol yang ditekan pada keypad 4x4 ditampilkan di layar OLED.

![Diagram wiring ESP32, keypad 4x4, dan OLED](wiring.png)

## Komponen

- 1x ESP32 DevKit
- 1x Keypad matrix 4x4
- 1x OLED SSD1306 128x64 (I2C)
- Kabel jumper

## Wiring

### Keypad ke ESP32

Urutan pin keypad dihitung dari kiri ke kanan.

| Pin ke- | Keypad | GPIO ESP32 | Tombol      |
| :-----: | :----: | :--------: | ----------- |
|    1    |   R1   |     19     | 1, 2, 3, A  |
|    2    |   R2   |     18     | 4, 5, 6, B  |
|    3    |   R3   |     32     | 7, 8, 9, C  |
|    4    |   R4   |     33     | \*, 0, #, D |
|    5    |   C1   |     25     | 1, 4, 7, \* |
|    6    |   C2   |     26     | 2, 5, 8, 0  |
|    7    |   C3   |     27     | 3, 6, 9, #  |
|    8    |   C4   |     14     | A, B, C, D  |

### OLED ke ESP32

| OLED |  ESP32  | Warna kabel |
| :--: | :-----: | ----------- |
| GND  |   GND   | Hitam       |
| VCC  |   3V3   | Merah       |
| SCL  | GPIO 22 | Kuning      |
| SDA  | GPIO 21 | Biru        |

## Catatan

GPIO 34 dan 35 tidak dipakai untuk baris keypad karena hanya bisa menjadi input dan tidak memiliki pull-up internal.

## Library

- `Keypad`
- `Adafruit SSD1306`
- `Adafruit GFX Library`

## Konfigurasi di Kode

```cpp
byte rowPins[4] = {19, 18, 32, 33};
byte colPins[4] = {25, 26, 27, 14};

Wire.begin(21, 22);                        // SDA, SCL
display.begin(SSD1306_SWITCHCAPVCC, 0x3C); // alamat I2C OLED
```
