// LED internal pada board DOIT ESP32 DEVKIT V1 umumnya terhubung ke GPIO 2
#define LED_BUILTIN 2

void setup() {
  // Memulai komunikasi serial dengan baud rate 115200
  Serial.begin(115200);
  
  // Mengatur pin LED sebagai output
  pinMode(LED_BUILTIN, OUTPUT);
  
  delay(1000);
  Serial.println("=== ESP32 Berhasil Dijalankan! ===");
}

void loop() {
  digitalWrite(LED_BUILTIN, HIGH); // Menyalakan LED biru di board
  Serial.println("Status: LED ON");
  delay(1000);                     // Tunggu 1 detik

  digitalWrite(LED_BUILTIN, LOW);  // Mematikan LED biru di board
  Serial.println("Status: LED OFF");
  delay(1000);                     // Tunggu 1 detik
}
