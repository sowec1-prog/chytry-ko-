#ifndef CONFIG_H
#define CONFIG_H

// Displej (ST7920)
#define DISP_CLK 30
#define DISP_DAT 17
#define DISP_CS  28

// Piny hardwaru
const int xMinPin = 18;      // Dioda / Indikace otevírání
const int beeperPin = 27;    // Bzučák
const int btnEncPin = 16;    // Tlačítko enkodéru
const int encA = 11;         // Enkodér A
const int encB = 10;         // Enkodér B
const int irSensorPin = 19;  // TCRT5000 optický senzor (DO)

// Piny pro krokový motor osy X na desce Melzi
const int X_STEP_PIN = 15;
const int X_DIR_PIN = 21;
const int X_ENABLE_PIN = 14;

#endif