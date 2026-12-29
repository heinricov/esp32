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