# ESP32 + DHT22

Membaca suhu dan kelembapan dari sensor DHT22 menggunakan ESP32, lalu menampilkannya di Serial Monitor.

## Komponen

- ESP32 DevKit
- Sensor DHT22
- Kabel jumper
- Resistor 10 kΩ (untuk rangkaian fisik)

## Diagram Wiring

![Diagram wiring ESP32 dan DHT22](wiring.png)

## Koneksi Pin

Urutan pin DHT22 dilihat dari depan, dari kiri ke kanan:

| No  | Pin DHT22 | Pin ESP32 | Keterangan        |
| --- | --------- | --------- | ----------------- |
| 1   | VCC       | 3V3       | Catu daya 3,3 V   |
| 2   | SDA       | GPIO 4    | Jalur data        |
| 3   | NC        | -         | Tidak dihubungkan |
| 4   | GND       | GND       | Ground            |

**Catatan:**

- Pada rangkaian fisik dengan sensor DHT22 tanpa modul, pasang resistor pull-up 10 kΩ antara SDA dan VCC. Modul DHT22 yang sudah berbentuk papan biasanya sudah memilikinya.
- Pin SDA pada DHT22 memakai protokol satu kabel, bukan I2C.

## Library

Instal lewat Arduino IDE (**Sketch > Include Library > Manage Libraries**):

- `DHT sensor library` oleh Adafruit
- `Adafruit Unified Sensor`

Jika memakai Wokwi, tambahkan kedua library tersebut lewat tab **Library Manager**.

## Cara Menjalankan

1. Rangkai komponen sesuai tabel di atas.
2. Buka `test.ino`. Arduino IDE mengharuskan file ini berada di folder bernama `test`.
3. Pilih board **ESP32 Dev Module** dan port yang sesuai, lalu klik **Upload**.
4. Buka Serial Monitor dengan baud rate **115200**.

## Contoh Output

```
Tes sensor DHT22 dengan ESP32
Suhu: 24.0 °C | Kelembapan: 40.0 %
```
