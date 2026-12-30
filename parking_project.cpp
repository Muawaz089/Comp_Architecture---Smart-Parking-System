#include <Servo.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);   // blank screen? try 0x3F
Servo entryGate;
Servo exitGate;

const int NUM_SLOTS = 3;              // use 2 if you have only 2 slots
int irPin[3]    = {2, 3, 4};
int redPin[3]   = {5, 6, 7};
int greenPin[3] = {8, 9, 10};

const int entryServo = 11;
const int entryTrig  = 12;
const int entryEcho  = 13;
const int exitTrig   = A0;
const int exitEcho   = A1;
const int exitServo  = A2;

const int ENTRY_RANGE = 4;            // cm
const int EXIT_RANGE  = 5;            // cm

void setup() {
  Serial.begin(9600);
  for (int i = 0; i < NUM_SLOTS; i++) {
    pinMode(irPin[i], INPUT_PULLUP);
    pinMode(redPin[i], OUTPUT);
    pinMode(greenPin[i], OUTPUT);
  }
  pinMode(entryTrig, OUTPUT);
  pinMode(entryEcho, INPUT);
  pinMode(exitTrig, OUTPUT);
  pinMode(exitEcho, INPUT);

  entryGate.attach(entryServo);
  exitGate.attach(exitServo);
  entryGate.write(0);
  exitGate.write(0);

  lcd.init();
  lcd.backlight();
}

// Distance in cm from an ultrasonic sensor (0 = no echo)
long getDistance(int trig, int echo) {
  digitalWrite(trig, LOW);
  delayMicroseconds(2);
  digitalWrite(trig, HIGH);
  delayMicroseconds(10);
  digitalWrite(trig, LOW);
  return pulseIn(echo, HIGH, 30000) * 0.034 / 2;
}

// Open a barrier, wait 3 seconds, close it
void openGate(Servo &gate) {
  gate.write(90);
  delay(3000);
  gate.write(0);
}

void loop() {
  // IR sensors and LEDs
  int freeSlots = 0;
  for (int i = 0; i < NUM_SLOTS; i++) {
    bool car = (digitalRead(irPin[i]) == LOW);
    digitalWrite(redPin[i], car);
    digitalWrite(greenPin[i], !car);
    if (!car) freeSlots++;

    Serial.print("IR");
    Serial.print(i + 1);
    Serial.print(car ? ": CAR  " : ": empty  ");
  }

  // LCD
  lcd.setCursor(0, 0);
  lcd.print("Free Slots: ");
  lcd.print(freeSlots);
  lcd.print("   ");
  lcd.setCursor(0, 1);
  if (freeSlots > 0) lcd.print("Welcome!        ");
  else               lcd.print("PARKING FULL    ");

  // Gate sensors
  long in = getDistance(entryTrig, entryEcho);
  delay(50);
  long out = getDistance(exitTrig, exitEcho);

  Serial.print("| Entry: ");
  Serial.print(in);
  Serial.print(" cm  Exit: ");
  Serial.print(out);
  Serial.println(" cm");

  // Entry gate: needs a free slot
  if (in > 0 && in <= ENTRY_RANGE) {
    if (freeSlots > 0) {
      Serial.println("Car entering");
      openGate(entryGate);
    } else {
      Serial.println("PARKING FULL");
    }
  }

  // Exit gate: always opens
  if (out > 0 && out <= EXIT_RANGE) {
    Serial.println("Car leaving");
    openGate(exitGate);
  }

  delay(200);
}
