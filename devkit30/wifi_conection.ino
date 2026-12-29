#include "WiFi.h"

int jumlahJaringan = 0;

void scanWiFi() {
  Serial.println("\nMemindai jaringan Wi-Fi...");
  
  // Mengecek apakah saat ini sedang terhubung ke suatu Wi-Fi
  String ssidAktif = "";
  if (WiFi.status() == WL_CONNECTED) {
    ssidAktif = WiFi.SSID();
  }

  // Memindai tanpa memutus koneksi Wi-Fi yang sedang aktif
  jumlahJaringan = WiFi.scanNetworks();

  if (jumlahJaringan == 0) {
    Serial.println("Tidak ada jaringan Wi-Fi yang ditemukan.");
  } else {
    Serial.print(jumlahJaringan);
    Serial.println(" jaringan ditemukan:");
    for (int i = 0; i < jumlahJaringan; ++i) {
      String namaWiFi = WiFi.SSID(i);
      
      Serial.print(i + 1);
      Serial.print(". ");
      Serial.print(namaWiFi);
      Serial.print(" (");
      Serial.print(WiFi.RSSI(i));
      Serial.print(" dBm)");

      // Menambahkan penanda jika Wi-Fi ini sedang terhubung
      if (ssidAktif.length() > 0 && namaWiFi == ssidAktif) {
        Serial.print(" (conected)");
      }
      Serial.println();
    }
  }

  Serial.println("\n--- Petunjuk Perintah ---");
  Serial.println("- Ketik 'scan' untuk memindai ulang.");
  Serial.println("- Ketik 'nomor_wifi,password' (contoh: 1,rahasia123) untuk menghubungkan.");
  Serial.println("- Ketik 'forget conection' untuk memutuskan koneksi saat ini.");
}

void hubungkanWiFi(String ssid, String password) {
  // Putuskan koneksi lama terlebih dahulu jika ingin berpindah jaringan
  if (WiFi.status() == WL_CONNECTED) {
    WiFi.disconnect();
    delay(100);
  }

  Serial.print("\nMencoba menghubungkan ke: ");
  Serial.println(ssid);

  WiFi.begin(ssid.c_str(), password.c_str());

  // Menunggu status koneksi maksimal 15 detik (30 x 500ms)
  int percobaan = 0;
  while (WiFi.status() != WL_CONNECTED && percobaan < 30) {
    delay(500);
    Serial.print(".");
    percobaan++;

    if (WiFi.status() == WL_CONNECT_FAILED) {
      break;
    }
  }
  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("password sukses");
    Serial.print(ssid);
    Serial.println(" is conection");
    Serial.print("Alamat IP: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("wrong password");
    WiFi.disconnect(true);
  }
}

void putuskanWiFi() {
  if (WiFi.status() == WL_CONNECTED) {
    String ssidLama = WiFi.SSID();
    // Memutuskan koneksi sekaligus menghapus kredensial sementara di RAM
    WiFi.disconnect(true);
    delay(200);
    Serial.print("\nKoneksi dari ");
    Serial.print(ssidLama);
    Serial.println(" berhasil diputuskan.");
  } else {
    Serial.println("\nTidak ada koneksi Wi-Fi yang sedang terhubung.");
  }
}

void setup() {
  Serial.begin(115200);
  WiFi.mode(WIFI_STA);
  WiFi.disconnect(true); // Memastikan tidak auto-connect ke sisa kredensial lama saat boot
  delay(500);

  scanWiFi();
}

void loop() {
  if (Serial.available() > 0) {
    String input = Serial.readStringUntil('\n');
    input.trim();

    if (input.equalsIgnoreCase("scan")) {
      scanWiFi();
    } 
    else if (input.equalsIgnoreCase("forget conection")) {
      putuskanWiFi();
    }
    else if (input.indexOf(',') > 0) {
      int posisiKoma = input.indexOf(',');
      int nomorPilihan = input.substring(0, posisiKoma).toInt();
      String passwordInput = input.substring(posisiKoma + 1);

      if (nomorPilihan >= 1 && nomorPilihan <= jumlahJaringan) {
        String ssidTerpilih = WiFi.SSID(nomorPilihan - 1);
        hubungkanWiFi(ssidTerpilih, passwordInput);
      } else {
        Serial.println("Nomor Wi-Fi tidak valid. Silakan cek daftar atau ketik 'scan'.");
      }
    } 
    else if (input.length() > 0) {
      Serial.println("Perintah tidak dikenal! Gunakan 'scan', 'nomor,password', atau 'forget conection'.");
    }
  }
}
