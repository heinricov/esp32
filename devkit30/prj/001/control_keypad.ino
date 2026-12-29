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

// Indeks 0 s/d 9 sesuai tombol angka
const char* groups[10] = {
  " .,-", "ABC", "DEF", "GHI", "JKL",
  "MNO", "PQR", "STU", "VWX", "YZ"
};

const unsigned long TAP_TIMEOUT = 1000; // ms
const unsigned int MAX_TEXT = 200;
const int COLS = 21;                    // karakter per baris
const int ROWS = 6;                     // baris teks di layar

String text = "";
bool letterMode = false;
bool capsOn = true;
char lastKey = 0;                       // tombol yang masih bisa diputar
int tapIndex = 0;
unsigned long lastTapTime = 0;

enum Screen { MENU, EDITOR, INFO };
Screen screen = MENU;

const char* menuItems[] = { "Ketik Teks", "Hapus Teks", "Tentang" };
const int MENU_COUNT = 3;
int menuIndex = 0;
String info = "";                       // isi layar informasi

void addChar(char c) {
  if (text.length() >= MAX_TEXT) text.remove(0, 1);
  text += c;
}

char applyCase(char c) {
  return capsOn ? c : (char)tolower(c);
}

void handleLetter(char key) {
  const char* group = groups[key - '0'];
  int len = strlen(group);

  if (key == lastKey && millis() - lastTapTime < TAP_TIMEOUT) {
    // Tombol sama ditekan lagi: ganti karakter terakhir
    tapIndex = (tapIndex + 1) % len;
    text.setCharAt(text.length() - 1, applyCase(group[tapIndex]));
  } else {
    tapIndex = 0;
    addChar(applyCase(group[0]));
  }
  lastKey = key;
  lastTapTime = millis();
}

void handleKey(char key) {
  if (letterMode && isDigit(key)) {
    handleLetter(key);
    return;
  }

  lastKey = 0; // tombol lain mengunci huruf yang sedang dipilih

  switch (key) {
    case 'A':                            // ganti mode angka/huruf
      letterMode = !letterMode;
      break;
    case 'B':                            // enter
      Serial.println(text.substring(text.lastIndexOf('\n') + 1));
      addChar('\n');
      break;
    case 'C':                            // capslock, hanya mode huruf
      if (letterMode) capsOn = !capsOn;
      break;
    case 'D':                            // hapus
      if (text.length() > 0) text.remove(text.length() - 1);
      break;
    default:                             // angka, *, #
      addChar(key);
  }
}

void drawEditor() {
  // Pecah teks menjadi baris, simpan hanya ROWS baris terakhir
  String lines[ROWS];
  int count = 1;
  String shown = text;
  if (lastKey == 0) shown += '_';        // kursor

  for (unsigned int i = 0; i < shown.length(); i++) {
    char c = shown[i];
    if (c == '\n' || lines[count - 1].length() >= COLS) {
      if (count < ROWS) {
        count++;
      } else {
        for (int r = 0; r < ROWS - 1; r++) lines[r] = lines[r + 1];
        lines[ROWS - 1] = "";
      }
    }
    if (c != '\n') lines[count - 1] += c;
  }

  display.clearDisplay();
  display.setCursor(0, 0);
  if (!letterMode) display.print("MODE: ANGKA");
  else display.print(capsOn ? "MODE: HURUF (ABC)" : "MODE: HURUF (abc)");
  display.drawFastHLine(0, 10, 128, SSD1306_WHITE);

  for (int r = 0; r < count; r++) {
    display.setCursor(0, 14 + r * 8);
    display.print(lines[r]);
  }
  display.display();
}

void drawMenu() {
  display.clearDisplay();
  display.setCursor(0, 0);
  display.print("MENU  A^ Bv C:Pilih");
  display.drawFastHLine(0, 10, 128, SSD1306_WHITE);
  for (int i = 0; i < MENU_COUNT; i++) {
    display.setCursor(0, 16 + i * 12);
    display.print(i == menuIndex ? "> " : "  ");
    display.print(menuItems[i]);
  }
  display.display();
}

void drawInfo() {
  display.clearDisplay();
  display.setCursor(0, 16);
  display.print(info);
  display.setCursor(0, 56);
  display.print("*: Kembali");
  display.display();
}

void updateDisplay() {
  if (screen == MENU) drawMenu();
  else if (screen == EDITOR) drawEditor();
  else drawInfo();
}

void selectMenu() {
  if (menuIndex == 0) {
    screen = EDITOR;
  } else if (menuIndex == 1) {
    text = "";
    info = "Teks sudah dihapus";
    screen = INFO;
  } else {
    info = "ESP32 Keypad + OLED";
    screen = INFO;
  }
}

void handleInput(char key) {
  if (key == '*' && screen != MENU) {   // kembali ke menu
    lastKey = 0;
    screen = MENU;
  } else if (screen == MENU) {
    if (key == 'A') menuIndex = (menuIndex + MENU_COUNT - 1) % MENU_COUNT;
    else if (key == 'B') menuIndex = (menuIndex + 1) % MENU_COUNT;
    else if (key == 'C') selectMenu();
  } else if (screen == EDITOR) {
    handleKey(key);
  }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak terdeteksi");
    while (true);
  }
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setTextWrap(false);
  updateDisplay();
}

void loop() {
  char key = keypad.getKey();
  if (key) {
    handleInput(key);
    updateDisplay();
  }

  // Waktu multi-tap habis: kunci huruf dan tampilkan kursor
  if (lastKey != 0 && millis() - lastTapTime >= TAP_TIMEOUT) {
    lastKey = 0;
    updateDisplay();
  }
}