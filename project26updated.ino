#include <LiquidCrystal.h>
LiquidCrystal lcd(8, 9, 4, 5, 6, 7);

enum Key { NONE, RIGHT, UP, DOWN, LEFT, SELECT };

Key readKey() {
  int v = analogRead(A0);

  if (v > 900) return NONE;
  if (v < 50)  return RIGHT;
  if (v < 200) return UP;
  if (v < 400) return DOWN;
  if (v < 600) return LEFT;
  return SELECT;
}

bool running = false;
unsigned long startMillis = 0;
unsigned long elapsedMillis = 0;

void setup() {
  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Teresa");
}

void loop() {
  // --- button handling (edge detect) ---
  static Key lastKey = NONE;
  Key k = readKey();

  // only act on NEW press (not holding)
  if (lastKey == NONE && k != NONE) {
    if (k == SELECT) {            // Start/Stop
      if (!running) {
        running = true;
        startMillis = millis();
      } else {
        running = false;
        elapsedMillis += (millis() - startMillis);
      }
    }

    if (k == RIGHT) {            // Reset
      running = false;
      elapsedMillis = 0;
      startMillis = millis();
    }
  }
  lastKey = k;

  // --- compute time ---
  unsigned long total = elapsedMillis;
  if (running) total += (millis() - startMillis);

  unsigned long seconds = total / 1000;
  unsigned long minutes = seconds / 60;
  seconds %= 60;

  // --- display row 2 ---
  lcd.setCursor(0, 1);
  if (minutes < 10) lcd.print("0");
  lcd.print(minutes);
  lcd.print(":");
  if (seconds < 10) lcd.print("0");
  lcd.print(seconds);
  lcd.print(running ? " RUN " : " STOP");

  delay(100);
}