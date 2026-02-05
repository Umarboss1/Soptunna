#include <Servo.h>
#include <U8glib.h>

// --- PINAR ---
int ledgreen = 7;
int ledred   = A0;

// Ultraljud – full-sensor
int sensorFullTrig = 4;
int sensorFullEcho = 5;

// Ultraljud – luck-sensor
int sensorTrig = 3;
int sensorEcho = 2;

// Servo
Servo Myservo;
int servoPin = 9;

// Display
U8GLIB_SSD1306_128X64 u8g(U8G_I2C_OPT_NO_ACK);

// Variabler
long duration;
int distance;
bool lockOpen = false;

// Timer-variabler
unsigned long servoTimer = 0;
const unsigned long openTime = 5000; // 5 sekunder

void setup() {
  pinMode(ledgreen, OUTPUT);
  pinMode(ledred, OUTPUT);

  pinMode(sensorFullTrig, OUTPUT);
  pinMode(sensorFullEcho, INPUT);

  pinMode(sensorTrig, OUTPUT);
  pinMode(sensorEcho, INPUT);

  Myservo.attach(servoPin);
  Myservo.write(90); // Lucka stängd

  digitalWrite(ledgreen, HIGH);
  digitalWrite(ledred, LOW);

  showStartScreen();
}

void loop() {

  // --- FULL-SENSOR ---
  digitalWrite(sensorFullTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(sensorFullTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensorFullTrig, LOW);

  duration = pulseIn(sensorFullEcho, HIGH, 20000);
  distance = (duration == 0) ? 999 : (duration * 0.034 / 2);

  // --- LUCK-SENSOR ---
  digitalWrite(sensorTrig, LOW);
  delayMicroseconds(2);
  digitalWrite(sensorTrig, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensorTrig, LOW);

  long durationLock = pulseIn(sensorEcho, HIGH, 20000);
  int distanceLock = (durationLock == 0) ? 999 : (durationLock * 0.034 / 2);

  // --- FULL LOGIK ---
  if (distance < 5) {
    digitalWrite(ledgreen, LOW);
    digitalWrite(ledred, HIGH);

    Myservo.write(90);   // Stäng luckan
    lockOpen = false;
    showFull();
  } 
  else {
    digitalWrite(ledgreen, HIGH);
    digitalWrite(ledred, LOW);

    // --- ÖPPNA LUCKA ---
    if (!lockOpen && distanceLock < 15) {
      Myservo.write(0);        // Öppna luckan
      lockOpen = true;
      servoTimer = millis();

      showSmiley();            // Visa smiley direkt
    }

    // --- STÄNG EFTER 5 SEK ---
    if (lockOpen && millis() - servoTimer >= openTime) {
      Myservo.write(90);       // Stäng luckan
      lockOpen = false;
      showStartScreen();
    }
  }

  delay(50); // Stabilitet
}

// --- DISPLAY-FUNKTIONER ---
void showStartScreen() {
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_unifont);
    u8g.drawStr(0, 10, "KEEP THE");
    u8g.drawStr(0, 25, "NATURE CLEAN");
    u8g.drawStr(0, 40, "BY THROWING");
    u8g.drawStr(0, 55, "TRASH INSIDE ME");
  } while (u8g.nextPage());
}

void showSmiley() {
  u8g.firstPage();
  do {
    u8g.drawCircle(64, 32, 25);
    u8g.drawDisc(54, 25, 3);
    u8g.drawDisc(74, 25, 3);
    u8g.drawLine(54, 40, 58, 44);
    u8g.drawLine(58, 44, 70, 44);
    u8g.drawLine(70, 44, 74, 40);
  } while (u8g.nextPage());
}

void showFull() {
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_unifont);
    u8g.drawStr(0, 20, "THE BIN IS FULL!");
    u8g.drawStr(0, 40, "PLEASE USE");
    u8g.drawStr(0, 55, "ANOTHER BIN");
  } while (u8g.nextPage());
}