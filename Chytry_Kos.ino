#include <U8glib.h>
#include "Config.h"
#include "MotorControl.h"

// Inicializace displeje
U8GLIB_ST7920_128X64_1X u8g(DISP_CLK, DISP_DAT, DISP_CS);

// Proměnné stavu menu
int menuIndex = 0;
bool blikaniAktivni = false;

// Proměnné pro plynulé čtení enkodéru
uint8_t old_a = HIGH;
unsigned long lastCheckTime = 0;

// Prototypy funkcí
void otevriKos();
void vykonejAkci(int index);

void setup() {
  pinMode(xMinPin, OUTPUT);
  pinMode(beeperPin, OUTPUT);
  pinMode(btnEncPin, INPUT_PULLUP);
  pinMode(encA, INPUT_PULLUP);
  pinMode(encB, INPUT_PULLUP);
  pinMode(irSensorPin, INPUT_PULLUP); // Digitální výstup z TCRT5000 modulu

  // Inicializace krokového motoru z modulu
  initMotor();
  
  old_a = digitalRead(encA);
}

void loop() {
  // 0. Neustálé hlídání TCRT5000 senzoru (při detekci překážky dá modul LOW)
  if (digitalRead(irSensorPin) == LOW) {
    otevriKos();
  }

  // 1. Plynulé čtení enkodéru (vzorkování každé 2ms)
  if (millis() - lastCheckTime >= 2) {
    lastCheckTime = millis();
    uint8_t a = digitalRead(encA);
    if (a != old_a) {
      if (a == LOW) {
        if (digitalRead(encB) == HIGH) {
          menuIndex++;
        } else {
          menuIndex--;
        }
        if (menuIndex < 0) menuIndex = 2;
        if (menuIndex > 2) menuIndex = 0;
      }
      old_a = a;
    }
  }

  // 2. Logika stisku tlačítka v menu
  if (digitalRead(btnEncPin) == LOW) {
    delay(50); 
    vykonejAkci(menuIndex);
    while (digitalRead(btnEncPin) == LOW);
  }

  // 3. Logika běžného ručního blikání
  if (blikaniAktivni) {
    digitalWrite(xMinPin, (millis() / 500) % 2);
  }

  // 4. Vykreslení menu na displej
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_5x7);
    u8g.drawStr(0, 10, "--- CHYTRO-KOS ---");
    u8g.drawStr(0, 25, (menuIndex == 0 ? "> Test bzučáku" : "  Test bzučáku"));
    u8g.drawStr(0, 35, (menuIndex == 1 ? "> Test otevření" : "  Test otevření"));
    u8g.drawStr(0, 45, (menuIndex == 2 ? "> Ruční blikání" : "  Ruční blikání"));
    u8g.drawStr(0, 60, blikaniAktivni ? "Stav: BLIKÁ" : "Stav: HLÍDÁ TCRT");
  } while(u8g.nextPage());
}

// Cyklus otevření koše
void otevriKos() {
  // 1. Pípnutí
  digitalWrite(beeperPin, HIGH);
  delay(150);
  digitalWrite(beeperPin, LOW);

  // Zobrazení na displeji
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_5x7);
    u8g.drawStr(10, 30, "OTVIRAM KOS...");
  } while(u8g.nextPage());

  // Otevření koše motorem (směr HIGH, např. 200 kroků)
  pohniMotorem(HIGH, 200); 

  // 2. Čekání 10 vteřin a blikání diody během otevření
  unsigned long startOpenTime = millis();
  while (millis() - startOpenTime < 10000) {
    digitalWrite(xMinPin, ((millis() / 250) % 2));
  }

  // Zobrazení na displeji
  u8g.firstPage();
  do {
    u8g.setFont(u8g_font_5x7);
    u8g.drawStr(10, 30, "ZAVIRAM KOS...");
  } while(u8g.nextPage());

  // 3. Zavření koše (opačný směr LOW, stejný počet kroků)
  pohniMotorem(LOW, 200);

  // Vypnutí diody
  digitalWrite(xMinPin, LOW);
  
  // Závěrečné pípnutí
  digitalWrite(beeperPin, HIGH);
  delay(80);
  digitalWrite(beeperPin, LOW);
  delay(80);
  digitalWrite(beeperPin, HIGH);
  delay(80);
  digitalWrite(beeperPin, LOW);
}

void vykonejAkci(int index) {
  if (index == 0) {
    digitalWrite(beeperPin, HIGH);
    delay(500);
    digitalWrite(beeperPin, LOW);
  } else if (index == 1) {
    otevriKos();
  } else if (index == 2) {
    blikaniAktivni = !blikaniAktivni;
    if (!blikaniAktivni) digitalWrite(xMinPin, LOW);
  }
}