#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// === KONFIGURASI PIN ===
const int rainPin = 34; 
const int trigPin = 5;
const int echoPin = 18;
const int buzzerPin = 23;
const int ledHijau = 4;    // Aman
const int ledKuning = 2;   // Waspada
const int ledMerah = 15;   // Bahaya

// === KALIBRASI UNTUK DEMO ===
const int dangerDistance = 4;          // < 4 cm = BANJIR (Bahaya!)
const int rainWarningThreshold = 2500; // < 2500 = Hujan Gerimis (Waspada)
const int rainDangerThreshold = 1800;  // < 1800 = Hujan Badai (Bahaya!)

void setup() {
  Serial.begin(115200);
  
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledHijau, OUTPUT);
  pinMode(ledKuning, OUTPUT);
  pinMode(ledMerah, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledHijau, LOW);
  digitalWrite(ledKuning, LOW);
  digitalWrite(ledMerah, LOW);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED gagal diakses! Cek kabel SDA/SCL."));
    for(;;);
  }
  display.clearDisplay();
  display.setTextColor(WHITE);
}

void loop() {
  // 1. Baca Sensor Hujan
  int rainValue = analogRead(rainPin);
  
  // 2. Baca Sensor Jarak Ultrasonik
  digitalWrite(trigPin, LOW); 
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH); 
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  // Tambahan timeout 30000 us (30ms = max ~5 meter) biar ESP32 tidak lag
  long duration = pulseIn(echoPin, HIGH, 30000);
  int distance = duration * 0.034 / 2;

  // Fail-safe jika pantulan gagal terbaca
  if (distance <= 0) {
    distance = 999; 
  }

  // Debug ke Serial Monitor (115200 baud)
  Serial.print("Duration: "); Serial.print(duration);
  Serial.print(" us | Distance: "); Serial.print(distance);
  Serial.print(" cm | Rain: "); Serial.println(rainValue);

  String status = "";

  // 3. Logika Penentuan Status
  if (distance < dangerDistance || rainValue < rainDangerThreshold) { 
    status = "BAHAYA!";
  } else if (rainValue < rainWarningThreshold) {
    status = "Waspada";
  } else {
    status = "Aman (Kering)";
  }

  // 4. Update Layar OLED
  display.clearDisplay();
  display.setCursor(0, 0); 
  display.setTextSize(1);
  display.println("Sistem Deteksi Air");
  
  display.setCursor(0, 20);
  display.print("Hujan: "); 
  display.println(rainValue);
  
  display.setCursor(0, 35);
  display.print("Jarak Air: "); 
  display.print(distance); 
  display.println(" cm");

  display.setCursor(0, 50);
  display.print("Status: "); 
  display.println(status