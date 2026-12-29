#include "WiFi.h"

void setup() {
  Serial.begin(115200);
  
  // Mengatur Wi-Fi ke mode Station dan memutus koneksi lama jika ada
  WiFi.mode(WIFI_STA);
  WiFi.disconnect();
  delay(100);

  Serial.println("=== Mulai Memindai Jaringan Wi-Fi ===");
}

void loop() {
  Serial.println("\nMemindai...");

  // Mencari jaringan Wi-Fi di sekitar
  int jumlahJaringan = WiFi.scanNetworks();

  if (jumlahJaringan == 0) {
    Serial.println("Tidak ada jaringan Wi-Fi yang ditemukan.");
  } else {
    Serial.print(jumlahJaringan);
    Serial.println(" jaringan ditemukan:");
    
    for (int i = 0; i < jumlahJaringan; ++i) {
      Serial.print(i + 1);
      Serial.print(". ");
      Serial.print(WiFi.SSID(i));        // Nama Wi-Fi (SSID)
      Serial.print(" (Sinyal: ");
      Serial.print(WiFi.RSSI(i));        // Kekuatan sinyal dalam dBm
      Serial.print(" dBm) | ");
      Serial.println((WiFi.encryptionType(i) == WIFI_AUTH_OPEN) ? "Terbuka" : "Terkunci");
      delay(10);
    }
  }

  // Tunggu 5 detik sebelum memindai ulang
  delay(5000);
}
