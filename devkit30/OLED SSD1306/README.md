# ESP32 + OLED I2C

Menghubungkan layar OLED I2C (SSD1306, 128x64) ke board ESP32 DevKit.

## Komponen

- 1x ESP32 DevKit
- 1x OLED I2C 4 pin (SSD1306, 128x64)
- 4x kabel jumper
- 1x kabel USB (yang mendukung transfer data)

## Wiring

![Diagram wiring ESP32 dan OLED I2C](wiring.png)

| Pin OLED | Pin ESP32 | Warna kabel | Fungsi     |
| -------- | --------- | ----------- | ---------- |
| GND      | GND       | Hitam       | Ground     |
| VCC      | 3V3       | Merah       | Daya 3,3 V |
| SCL      | GPIO 22   | Hijau       | Clock I2C  |
| SDA      | GPIO 21   | Biru        | Data I2C   |

> **Perhatian:** urutan pin tiap modul OLED bisa berbeda (GND-VCC atau VCC-GND). Cek tulisan pada modul sebelum memberi daya.

## Library

Pasang lewat Arduino IDE (**Library Manager**):

- Adafruit SSD1306
- Adafruit GFX Library

## Kode Tes

```cpp
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

void setup() {
  Serial.begin(115200);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal");
    while (true) delay(100);
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Halo ESP32!");
  display.display();
}

void loop() {}
```

## Cara Menjalankan

1. Rangkai sesuai tabel wiring.
2. Di Arduino IDE, pilih board **ESP32 Dev Module** dan port yang sesuai.
3. Upload kode.
4. Layar akan menampilkan `Halo ESP32!`.

## Troubleshooting

- **Layar kosong:** cek kabel, lalu coba alamat `0x3D` atau jalankan I2C scanner.
- **Tampilan bergeser atau acak:** chip mungkin SH1106 (umum pada layar 1,3 inci). Gunakan library Adafruit SH110X dan sesuaikan kodenya.
- **Gagal upload:** tahan tombol **Boot** saat muncul tulisan `Connecting...`.
