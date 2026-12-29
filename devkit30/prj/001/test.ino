#include <Wire.h>
#include <Keypad.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);

char keys[4][4] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};
byte rowPins[4] = {19, 18, 32, 33};
byte colPins[4] = {25, 26, 27, 14};
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, 4, 4);

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak terdeteksi");
    while (true);
  }
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("Tekan...");
  display.display();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    Serial.println(key);
    display.clearDisplay();
    display.setCursor(0, 0);
    display.print("Tombol: ");
    display.print(key);
    display.display();
  }
}