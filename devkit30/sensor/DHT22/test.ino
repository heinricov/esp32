#include <DHT.h>

#define DHT_PIN 4        // Pin SDA (data) DHT22 ke GPIO 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();
  Serial.println("Tes sensor DHT22 dengan ESP32");
}

void loop() {
  delay(2000);  // DHT22 hanya bisa dibaca setiap 2 detik

  float kelembapan = dht.readHumidity();
  float suhu = dht.readTemperature();  // Celsius

  if (isnan(kelembapan) || isnan(suhu)) {
    Serial.println("Gagal membaca sensor DHT22, periksa wiring!");
    return;
  }

  Serial.print("Suhu: ");
  Serial.print(suhu, 1);
  Serial.print(" °C | Kelembapan: ");
  Serial.print(kelembapan, 1);
  Serial.println(" %");
}