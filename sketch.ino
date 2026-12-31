#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

const int TRIG = 9, ECHO = 10, SERVO_PIN = 6, BUZZER = 7, LED = 8;
const int MAX_CM = 100;    // radar range
const int ALERT_CM = 30;   // alarm distance
const int STEP = 5;        // degrees per reading
const int CX = 64, CY = 63, R = 55;

Adafruit_SSD1306 oled(128, 64, &Wire, -1);
Servo radar;
byte blip[180 / STEP + 1]; // 0 = nothing at this angle

int readDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long t = pulseIn(ECHO, HIGH, 30000);
  if (t == 0) return 0;          // no echo
  int cm = t * 0.0343 / 2;       // speed of sound, there and back
  return (cm <= MAX_CM) ? cm : 0;
}

void drawRadar(int angle, int cm) {
  oled.clearDisplay();
  oled.drawCircle(CX, CY, R, SSD1306_WHITE);
  oled.drawCircle(CX, CY, R * 2 / 3, SSD1306_WHITE);
  oled.drawCircle(CX, CY, R / 3, SSD1306_WHITE);

  float a = radians(angle);
  oled.drawLine(CX, CY, CX + R * cos(a), CY - R * sin(a), SSD1306_WHITE);

  for (int i = 0; i <= 180 / STEP; i++) {
    if (blip[i] == 0) continue;
    float b = radians(i * STEP);
    float r = (float)blip[i] * R / MAX_CM;
    oled.fillCircle(CX + r * cos(b), CY - r * sin(b), 2, SSD1306_WHITE);
  }

  oled.setCursor(0, 0);
  oled.print(angle);
  oled.print(F("deg"));
  oled.setCursor(92, 0);
  if (cm) { oled.print(cm); oled.print(F("cm")); }
  else oled.print(F("--"));
  oled.display();
}

void scanAt(int angle) {
  radar.write(angle);
  delay(40);                     // let the servo settle
  int cm = readDistance();
  blip[angle / STEP] = cm;

  bool alert = cm > 0 && cm <= ALERT_CM;
  digitalWrite(LED, alert);
  if (alert) tone(BUZZER, 1500, 60);

  drawRadar(angle, cm);
  Serial.print(angle);
  Serial.print(',');
  Serial.println(cm);
}

void setup() {
  Serial.begin(9600);
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  pinMode(BUZZER, OUTPUT);
  pinMode(LED, OUTPUT);
  radar.attach(SERVO_PIN);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED not found"));
    while (true);
  }
  oled.setTextColor(SSD1306_WHITE);
}

void loop() {
  for (int a = 0; a <= 180; a += STEP) scanAt(a);
  for (int a = 180 - STEP; a > 0; a -= STEP) scanAt(a);
}