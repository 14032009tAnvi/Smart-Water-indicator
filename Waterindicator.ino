#define BLYNK_TEMPLATE_ID "TMPL3C33t5HyJ"
#define BLYNK_TEMPLATE_NAME "water level"
#define BLYNK_AUTH_TOKEN "A7Qw-XxGDaDZZdQMAn-D7mc7bR8ptglW"

#include <ESP8266WiFi.h>
#include <Wire.h>
#include <Adafruit_SSD1306.h>
#include <BlynkSimpleEsp8266.h>

#define TRIG_PIN D5
#define ECHO_PIN D6
#define BUZZER_PIN D7

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define MAX_DEPTH_CM 10.0
#define MIN_DISTANCE_CM 2.5

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

char ssid[] = "RIYA 0303";
char pass[] = "0W1|6c05";

BlynkTimer timer;
bool notified = false;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("Starting...");

  Wire.begin(D2, D1);

  Serial.println("Connecting to WiFi & Blynk...");
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);

  Serial.println("Connected to Blynk!");

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // BUZZER SETUP
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED init failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println("Water Monitor Init");
  display.display();

  timer.setInterval(2000L, measureWaterLevel);
}

void loop() {
  Blynk.run();
  timer.run();
}

void measureWaterLevel() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  float distance = duration * 0.034 / 2;

  if (distance < MIN_DISTANCE_CM) distance = MIN_DISTANCE_CM;
  if (distance > MAX_DEPTH_CM) distance = MAX_DEPTH_CM;

  int percent = map(distance, MIN_DISTANCE_CM, MAX_DEPTH_CM, 100, 0);

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.print(" cm, Level: ");
  Serial.print(percent);
  Serial.println("%");

  updateDisplay(percent);
  handleBlynk(percent);

  Blynk.virtualWrite(V0, percent);
}

void updateDisplay(int percent) {
  display.clearDisplay();

  display.setTextSize(2);
  display.setCursor(0, 5);
  display.print("Level:");
  display.print(percent);
  display.println("%");

  int barHeight = map(percent, 0, 100, 0, 40);
  display.drawRect(100, 20, 20, 40, SSD1306_WHITE);
  display.fillRect(100, 60 - barHeight, 20, barHeight, SSD1306_WHITE);

  display.display();
}

void handleBlynk(int percent) {

  // FAST & LOUD BUZZER (continuous aggressive)
  if (percent >= 80) {
    tone(BUZZER_PIN, 2500);   // high frequency = sharp loud sound
  } else {
    noTone(BUZZER_PIN);
  }

  // Blynk notification
  if (percent >= 80 && !notified) {
    Blynk.logEvent("water_high", "Water level 80%! Overflow risk.");
    notified = true;
  }

  if (percent < 75) {
    notified = false;
  }
}