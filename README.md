# 🗑️ Chytrý odpadkový koš z 3D tiskárny (Deska Melzi)

Tento projekt recykluje starou řídící desku **Melzi** (z 3D tiskárny typu Ender 3 / Prusa i3 klonů) a dává jí nový smysl – ovládá **automatický odpadkový koš** pomocí optického senzoru, krokového motoru a grafického displeje.

---

## 🚀 Co projekt dělá?
1. **Hlídá okolí:** V klidovém stavu systém neustále čte infračervený senzor překážek (`TCRT5000`).
2. **Otevření koše:** Jakmile pod něj mávneš rukou, deska zapíská bzučákem, zobrazí hlášku na displeji a pomocí krokového motoru na ose X otevře víko.
3. **Akce při otevření:** Po celou dobu otevření (10 vteřin) bliká indikační dioda.
4. **Zavření koše:** Po uplynutí 10 vteřin motor otočí chod zpět, zavře víko, vypne blikání a vrátí se do režimu hlídání.
5. **Interaktivní menu:** Pomocí rotačního enkodéru s tlačítkem můžeš v menu ručně testovat bzučák, otevření koše nebo zapnout/vypnout ruční blikání.

---

## 🛠️ Použitý hardware
* **Řídící deska:** Melzi (ATmega s bootloaderem Sanguino)
* **Displej:** ST7920 128x64 (řízený knihovnou `U8glib`)
* **Senzor:** Optický IR senzor **TCRT5000** (s modulem LM393)
* **Pohon:** Krokový motor na ose X (využívá integrovaný driver na desce)
* **Ovládání:** Rotační enkodér s tlačítkem
* **Výstupy:** Bzučák a indikační LED dioda

---

## 🔌 Zapojení pinů (Pinout)

| Komponenta | Pin na desce Melzi | Popis |
| :--- | :--- | :--- |
| **Displej (CLK)** | `30` | Hodiny displeje |
| **Displej (DAT)** | `17` | Datový pin displeje |
| **Displej (CS)** | `28` | Chip Select displeje |
| **Enkodér (A)** | `11` | Signál A rotačního enkodéru |
| **Enkodér (B)** | `10` | Signál B rotačního enkodéru |
| **Tlačítko enkodéru** | `16` | Stisk tlačítka |
| **IR Senzor (TCRT5000)** | `19` | Digitální výstup (DO) – např. Y-min |
| **Krokový motor (STEP)** | `15` | Osa X – krok |
| **Krokový motor (DIR)** | `12` / `21` | Osa X – směr |
| **Krokový motor (ENABLE)** | `14` | Osa X – povolení driveru |
| **Bzučák** | `27` | Akustická signalizace |
| **Indikační dioda** | `18` | LED / X-min konektor |

---

## 📂 Struktura projektu
* `Chytry_Kos.ino` – Hlavní soubor (smyčka loop, obsluha displeje a enkodéru)
* `Config.h` – Centrální definice všech použitých pinů
* `MotorControl.h` – Hlavičkový soubor pro krokový motor
* `MotorControl.cpp` – Samotná logika točení motorem (kroky, rychlost, enable)

---

## 💻 Jak to spustit?
1. Otevři složku projektu v **Arduino IDE**.
2. Ujisti se, že máš nainstalovanou knihovnu **`U8glib`** pro displej.
3. celý projekt dej do složky Chytry_Kos
4. spust Chytry_Kos.ino
5. V desce zvol správný procesor (např. *Sanguino* s ATmega1284p/644p podle toho, co tvá Melzi deska vyžaduje).
6. Připoj desku přes USB a nahrát kód!
7. v IDE musíš nainstalovat https://raw.githubusercontent.com/Lauszus/Sanguino/master/package_lauszus_sanguino_index.json
8. vyber desku sanguino , procesor ATmega1284P(16MHz)
