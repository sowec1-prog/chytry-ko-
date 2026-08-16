#include "MotorControl.h"
#include "Config.h"

void initMotor() {
  pinMode(X_STEP_PIN, OUTPUT);
  pinMode(X_DIR_PIN, OUTPUT);
  pinMode(X_ENABLE_PIN, OUTPUT);
  digitalWrite(X_ENABLE_PIN, HIGH); // Ve výchozím stavu vypnuto (disabled)
}

void pohniMotorem(bool smer, int kroky) {
  digitalWrite(X_ENABLE_PIN, LOW); // Zapne driver
  digitalWrite(X_DIR_PIN, smer);   // Nastaví směr
  
  for (int i = 0; i < kroky; i++) {
    digitalWrite(X_STEP_PIN, HIGH);
    delayMicroseconds(800);        // Rychlost otáčení
    digitalWrite(X_STEP_PIN, LOW);
    delayMicroseconds(800);
  }
  
  digitalWrite(X_ENABLE_PIN, HIGH); // Vypne driver, aby šetřil proud a netopil
}