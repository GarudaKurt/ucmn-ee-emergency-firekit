#include <Servo.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define i2c_Address 0x3C

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

Servo servo;

const int servoPin = 3;
const int flamePin = 5;
const int ssrPin = 4;

unsigned long servoStartTime = 0;
unsigned long oledPrevTime = 0;

bool isFlameActive = false;
bool servoRunning = false;

int fireFrame = 0;
int standbyFrame = 0;

void setup() {

  Serial.begin(9600);

  servo.attach(servoPin);
  servo.write(180);

  pinMode(ssrPin, OUTPUT);
  pinMode(flamePin, INPUT_PULLUP);

  digitalWrite(ssrPin, LOW);

  delay(250);

  if (!display.begin(i2c_Address, true)) {
    Serial.println("OLED failed");
    while (true);
  }

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(20, 25);
  display.println("System Ready");
  display.display();
}

void loop() {

  int flameStatus = digitalRead(flamePin);
  Serial.print("Status: ");
  Serial.println(flameStatus);
  if (flameStatus == LOW && !servoRunning) {

    isFlameActive = true;
    servoRunning = true;
    servoStartTime = millis();

    servo.write(0);
    digitalWrite(ssrPin, HIGH);
  }

  if (servoRunning && millis() - servoStartTime >= 5000) {

    servo.write(180);
    digitalWrite(ssrPin, LOW);

    servoRunning = false;
    isFlameActive = false;
  }

  if (millis() - oledPrevTime >= 200) {

    oledPrevTime = millis();

    if (isFlameActive) {
      fireAnimation();
    } else {
      standbyAnimation();
    }
  }
}

void fireAnimation() {

  display.clearDisplay();

  if (fireFrame == 0) {
    display.fillTriangle(40, 60, 64, 10, 88, 60, SH110X_WHITE);
  } 
  else if (fireFrame == 1) {
    display.fillTriangle(45, 60, 64, 20, 83, 60, SH110X_WHITE);
  } 
  else {
    display.fillTriangle(50, 60, 64, 15, 78, 60, SH110X_WHITE);
  }

  display.setCursor(30, 0);
  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.println("FIRE ALERT!");

  display.display();

  fireFrame++;
  if (fireFrame > 2) fireFrame = 0;
}

void standbyAnimation() {

  display.clearDisplay();

  display.setTextSize(2);
  display.setTextColor(SH110X_WHITE);

  display.setCursor(10, 20);
  display.print("System");

  display.setCursor(10, 40);
  display.print("Standby");

  display.setTextSize(1);
  display.setCursor(95, 40);

  for (int i = 0; i < standbyFrame; i++) {
    display.print(".");
  }

  display.display();

  standbyFrame++;
  if (standbyFrame > 3) standbyFrame = 0;
}