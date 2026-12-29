# Sensor Jarak HC-SR04 dengan ESP32

Membaca jarak dengan sensor ultrasonik HC-SR04 dan menampilkannya di Serial Monitor.

## Diagram Wiring

![Wiring HC-SR04 ke ESP32](./wiring.png)

## Komponen

- 1x board ESP32 DevKit
- 1x sensor ultrasonik HC-SR04
- Kabel jumper
- Resistor 1 kΩ dan 2 kΩ (untuk hardware asli)

## Sambungan Pin

| HC-SR04 | ESP32   | Warna kabel |
| ------- | ------- | ----------- |
| VCC     | 5V      | Merah       |
| TRIG    | GPIO 5  | Hijau       |
| ECHO    | GPIO 18 | Kuning      |
| GND     | GND     | Hitam       |

## Catatan untuk Hardware Asli

Pin ECHO mengeluarkan sinyal 5V, sedangkan GPIO ESP32 hanya aman untuk 3,3V. Pasang pembagi tegangan pada jalur ECHO:

```
ECHO ──[1kΩ]──┬── GPIO 18
              │
            [2kΩ]
              │
             GND
```

Pembagi tegangan ini tidak digambarkan pada diagram di atas. Untuk simulasi (misalnya Wokwi), ECHO boleh langsung disambung ke GPIO 18.

## Kode Program

```cpp
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
}

void loop() {
  // Kirim pulsa trigger 10 µs
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Baca lama pantulan (timeout 30 ms)
  long durasi = pulseIn(ECHO_PIN, HIGH, 30000);

  if (durasi == 0) {
    Serial.println("Tidak ada pantulan");
  } else {
    float jarak = durasi * 0.0343 / 2;  // cm
    Serial.print("Jarak: ");
    Serial.print(jarak);
    Serial.println(" cm");
  }

  delay(500);
}
```

## Cara Menjalankan

1. Sambungkan komponen sesuai tabel di atas.
2. Upload kode ke ESP32 (atau jalankan simulasinya).
3. Buka Serial Monitor dengan baud rate **115200**.

## Cara Kerja

ESP32 mengirim pulsa 10 µs ke TRIG, lalu sensor memancarkan gelombang ultrasonik. Lama sinyal HIGH pada ECHO sebanding dengan waktu tempuh pergi-pulang, sehingga:

```
jarak (cm) = durasi (µs) × 0,0343 / 2
```
