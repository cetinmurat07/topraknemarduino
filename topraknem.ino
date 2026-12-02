#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int sensorPin = A0;
const int buzzerPin = 9;

const int alarmEsigi = 3;                     // bu seviye ve altı "kuru" sayılır
const unsigned long olcumAraligi = 500;       // ms: sensör okuma ve ekran güncelleme sıklığı
const unsigned long alarmAraligi = 20000;     // ms: toprak kuru kaldıkça bip tekrarı
const unsigned long bipSuresi = 200;          // ms

unsigned long sonOlcum = 0;
unsigned long sonAlarm = 0;
bool alarmAktif = false;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    for(;;);
  }
  display.clearDisplay();
}

void loop() {
  unsigned long simdi = millis();

  // delay() kullanmıyoruz: Arduino hiç beklemediği için sensör ve ekran
  // alarm çalarken de güncellenmeye devam eder.
  if (simdi - sonOlcum < olcumAraligi) {
    return;
  }
  sonOlcum = simdi;

  int hamDeger = analogRead(sensorPin);

  // 1023 (kuru) - 400 (ıslak) aralığını 1-10 seviyesine dönüştür
  int nemSeviyesi = map(hamDeger, 1023, 400, 1, 10);
  nemSeviyesi = constrain(nemSeviyesi, 1, 10);

  // OLED Ekran Güncelleme
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(WHITE);
  display.setCursor(0,0);
  display.print("Toprak Nem (1-10)");
  display.setCursor(0,15);
  display.setTextSize(2);
  display.print("Seviye: ");
  display.print(nemSeviyesi);
  display.display();

  // Alarm Mantığı: Seviye 3 ve altı ise (1, 2, 3) hemen bir bip,
  // toprak kuru kaldıkça her 20 saniyede bir tekrar.
  if (nemSeviyesi <= alarmEsigi) {
    if (!alarmAktif || simdi - sonAlarm >= alarmAraligi) {
      tone(buzzerPin, 200, bipSuresi);   // süreli tone() programı bekletmez
      sonAlarm = simdi;
      alarmAktif = true;
    }
  } else {
    // Toprak sulandı: alarm sıfırlanır, bir sonraki kurumada hemen bip çalar
    alarmAktif = false;
  }
}
