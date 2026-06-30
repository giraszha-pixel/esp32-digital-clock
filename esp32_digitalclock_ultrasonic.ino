#include <WiFi.h>
#include <time.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// HC-SR04
#define TRIG_PIN 5
#define ECHO_PIN 18

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const char* ssid = "MESS UNHAN RI";
const char* password = "";

// WIB (GMT+7)
const long gmtOffset_sec = 7 * 3600;
const int daylightOffset_sec = 0;

const char* hari[] = {
  "Minggu","Senin","Selasa","Rabu",
  "Kamis","Jumat","Sabtu"
};

const char* bulan[] = {
  "Jan","Feb","Mar","Apr",
  "Mei","Jun","Jul","Agu",
  "Sep","Okt","Nov","Des"
};

// =========================
// Koneksi WiFi
// =========================
void connectWiFi() {

  if (WiFi.status() == WL_CONNECTED)
    return;

  WiFi.begin(ssid, password);

  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(5, 25);
  display.print("Menghubungkan WiFi...");
  display.display();

  int timeout = 0;

  while (WiFi.status() != WL_CONNECTED && timeout < 30) {
    delay(500);
    timeout++;
  }
}

// =========================
// Baca HC-SR04
// =========================
float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return 999;
  }

  return duration * 0.0343 / 2.0;
}

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED gagal");
    while (true);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  connectWiFi();

  configTime(
    gmtOffset_sec,
    daylightOffset_sec,
    "pool.ntp.org",
    "time.nist.gov"
  );

  struct tm timeinfo;

  while (!getLocalTime(&timeinfo)) {
    delay(500);
  }
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  // =========================
  // Baca jarak
  // =========================
  float distance = readDistance();

  // Jika tidak ada orang mendekat
  if (distance > 50) {
    display.clearDisplay();
    display.display();
    delay(500);
    return;
  }

  struct tm timeinfo;

  if (!getLocalTime(&timeinfo)) {
    return;
  }

  char jamStr[10];

  sprintf(jamStr,
          "%02d:%02d:%02d",
          timeinfo.tm_hour,
          timeinfo.tm_min,
          timeinfo.tm_sec);

  display.clearDisplay();

  // Bingkai luar
  display.drawRoundRect(0, 0, 128, 64, 4, WHITE);

  // Hari
  display.setTextSize(1);
  display.setCursor(5, 4);
  display.print(hari[timeinfo.tm_wday]);

  // Indikator WiFi
  if (WiFi.status() == WL_CONNECTED) {
    display.fillCircle(120, 8, 2, WHITE);
  }

  // Tanggal
  display.setCursor(5, 15);
  display.print(timeinfo.tm_mday);
  display.print(" ");
  display.print(bulan[timeinfo.tm_mon]);
  display.print(" ");
  display.print(timeinfo.tm_year + 1900);

  // Jarak HC-SR04
  display.setCursor(88, 15);
  display.print((int)distance);
  display.print("cm");

  // Garis pemisah
  display.drawLine(3, 26, 125, 26, WHITE);

  // Jam besar
  display.setTextSize(2);

  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(jamStr, 0, 0, &x1, &y1, &w, &h);

  display.setCursor((128 - w) / 2, 38);
  display.print(jamStr);

  display.display();

  delay(1000);
}