# ESP32 Development Board (38 Pin)

![Modul ESP32 DevKit 38 pin](esp32.png)

## Deskripsi

ESP32 adalah mikrokontroler buatan Espressif Systems dengan Wi-Fi dan Bluetooth terintegrasi. Board pada gambar merupakan tipe DevKitC 38 pin (umumnya memakai modul ESP32-WROOM-32), yang banyak digunakan untuk proyek IoT, otomasi rumah, robotika, dan pembelajaran.

## Spesifikasi Utama

Spesifikasi dapat sedikit berbeda antar varian dan produsen.

| Fitur           | Keterangan                                  |
| --------------- | ------------------------------------------- |
| Prosesor        | Xtensa LX6 32-bit dual-core, hingga 240 MHz |
| Memori          | 520 KB SRAM, 448 KB ROM                     |
| Flash           | Umumnya 4 MB                                |
| Wi-Fi           | 802.11 b/g/n, 2,4 GHz                       |
| Bluetooth       | v4.2 BR/EDR dan BLE                         |
| Tegangan logika | 3,3 V                                       |
| ADC             | 12-bit                                      |
| DAC             | 2 kanal, 8-bit                              |
| Antarmuka       | UART, SPI, I2C, I2S, PWM, CAN (TWAI)        |

## Bagian-Bagian Board

- **Modul ESP32**: inti board, berisi chip ESP32, memori flash, dan antena PCB.
- **Port Micro USB**: untuk catu daya, mengunggah program, dan komunikasi serial.
- **Chip USB-to-UART**: penghubung komputer dengan ESP32 (biasanya CP2102 atau CH340).
- **Regulator tegangan**: menurunkan 5 V menjadi 3,3 V.
- **Tombol EN**: me-reset board.
- **Tombol Boot**: masuk ke mode unggah (download mode) jika proses otomatis gagal.

## Pinout

Urutan dari atas ke bawah, dengan port USB berada di bawah.

### Sisi Kiri

| Label | GPIO | Fungsi                            |
| ----- | ---- | --------------------------------- |
| 3V3   | -    | Daya 3,3 V                        |
| EN    | -    | Enable / reset                    |
| VP    | 36   | ADC1, hanya input                 |
| VN    | 39   | ADC1, hanya input                 |
| 34    | 34   | ADC1, hanya input                 |
| 35    | 35   | ADC1, hanya input                 |
| 32    | 32   | ADC1, Touch                       |
| 33    | 33   | ADC1, Touch                       |
| 25    | 25   | ADC2, DAC1                        |
| 26    | 26   | ADC2, DAC2                        |
| 27    | 27   | ADC2, Touch                       |
| 14    | 14   | ADC2, Touch, HSPI SCK             |
| 12    | 12   | ADC2, Touch, HSPI MISO, strapping |
| GND   | -    | Ground                            |
| 13    | 13   | ADC2, Touch, HSPI MOSI            |
| D2    | 9    | Terhubung ke flash                |
| D3    | 10   | Terhubung ke flash                |
| CMD   | 11   | Terhubung ke flash                |
| 5V    | -    | Daya 5 V                          |

### Sisi Kanan

| Label | GPIO | Fungsi                          |
| ----- | ---- | ------------------------------- |
| GND   | -    | Ground                          |
| 23    | 23   | VSPI MOSI                       |
| 22    | 22   | I2C SCL                         |
| TX    | 1    | UART0 TX                        |
| RX    | 3    | UART0 RX                        |
| 21    | 21   | I2C SDA                         |
| GND   | -    | Ground                          |
| 19    | 19   | VSPI MISO                       |
| 18    | 18   | VSPI SCK                        |
| 5     | 5    | VSPI CS, strapping              |
| 17    | 17   | UART2 TX                        |
| 16    | 16   | UART2 RX                        |
| 4     | 4    | ADC2, Touch                     |
| 0     | 0    | ADC2, Touch, Boot, strapping    |
| 2     | 2    | ADC2, Touch, strapping          |
| 15    | 15   | ADC2, Touch, HSPI CS, strapping |
| D1    | 8    | Terhubung ke flash              |
| D0    | 7    | Terhubung ke flash              |
| CLK   | 6    | Terhubung ke flash              |

## Hal yang Perlu Diperhatikan

- Pin GPIO **tidak toleran 5 V**. Gunakan level shifter untuk sinyal 5 V.
- **GPIO 6-11** dipakai oleh memori flash, jadi jangan digunakan.
- **GPIO 34, 35, 36, 39** hanya bisa input dan tidak memiliki pull-up/pull-down internal.
- **GPIO 0, 2, 5, 12, 15** adalah pin strapping. Kondisinya saat boot memengaruhi cara board menyala.
- **ADC2** tidak dapat diandalkan saat Wi-Fi aktif. Gunakan ADC1.
- Pilih **satu sumber daya saja**: USB, pin 5V, atau pin 3V3.
- Pada varian WROVER, GPIO 16 dan 17 dipakai oleh PSRAM.

## Memulai dengan Arduino IDE

1. Buka **File > Preferences**, lalu tambahkan URL berikut pada _Additional boards manager URLs_:
   ```
   https://espressif.github.io/arduino-esp32/package_esp32_index.json
   ```
2. Buka **Boards Manager**, cari `esp32`, lalu instal paket dari Espressif Systems.
3. Pilih board **ESP32 Dev Module** dan port yang sesuai.
4. Unggah program. Jika gagal tersambung, tahan tombol **Boot** sampai proses unggah dimulai.

## Contoh Program: Blink

Hubungkan LED ke GPIO 2 melalui resistor 220-330 ohm ke GND. Sebagian board sudah memiliki LED bawaan di pin ini.

```cpp
const int LED_PIN = 2;

void setup() {
  pinMode(LED_PIN, OUTPUT);
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(1000);
  digitalWrite(LED_PIN, LOW);
  delay(1000);
}
```

## Referensi

- Dokumentasi Espressif: https://docs.espressif.com
