#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

const int sensorPin = A0;
const int buzzerPin = 9;

void setup() {
  Serial.begin(9600);
  pinMode(buzzerPin, OUTPUT);
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    for(;;); 
  }
  display.clearDisplay();
}

void loop() {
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

  // Alarm Mantığı: Seviye 3 ve altı ise (1, 2, 3) alarm çal
  if (nemSeviyesi <= 3) {
    tone(buzzerPin, 200);
    delay(200);
    noTone(buzzerPin);
    delay(19800); // 20 saniye beklerken ekran sabit kalır
  } else {
    // Nem seviyesi 3'ün üzerindeyse alarm çalmaz
    delay(500);
  }
}