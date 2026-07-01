/*
 * Clock Diagnostic (multi-pin) for Game Boy Printer Emulator on XIAO ESP32-S3
 *
 * Counts signal edges on all three link lines at once, so it does NOT matter
 * which wire is really the clock. If the Game Boy toggles anything during a
 * print, we'll see edges climb on whichever pin carries the clock.
 *
 * Wiring (through the BSS138 level shifter):
 *   assumed SC (clock) -> D0
 *   assumed SO (GB out)-> D1
 *   assumed SI (GB in) -> D3
 *   GND                -> common ground
 *
 * How to read:
 *   Idle (GB on, not printing): all counts should sit still.
 *     The "idle=" values show the resting logic level of each pin.
 *   Press Print: the pin carrying the real clock should jump by THOUSANDS.
 *     - If D0 climbs  -> clock is where you think; problem is elsewhere.
 *     - If D1 or D3 climbs instead -> pinout is mirrored/swapped; the real
 *       clock is on that pin. Rewire so the clock lands on D0.
 *     - If NOTHING climbs on any pin -> the Game Boy is not clocking at all
 *       (print not triggered, or clock wire not actually connected to the GB).
 */

volatile uint32_t cntD0 = 0;
volatile uint32_t cntD1 = 0;
volatile uint32_t cntD3 = 0;

void IRAM_ATTR edgeD0() { cntD0++; }
void IRAM_ATTR edgeD1() { cntD1++; }
void IRAM_ATTR edgeD3() { cntD3++; }

void setup()
{
  Serial.begin(115200);
  while (!Serial) { ; }

  pinMode(D0, INPUT);
  pinMode(D1, INPUT);
  pinMode(D3, INPUT);

  attachInterrupt(digitalPinToInterrupt(D0), edgeD0, CHANGE);
  attachInterrupt(digitalPinToInterrupt(D1), edgeD1, CHANGE);
  attachInterrupt(digitalPinToInterrupt(D3), edgeD3, CHANGE);

  Serial.println("// Multi-pin edge counter ready");
  Serial.println("// Press Print - the pin carrying the clock will jump by thousands");
}

void loop()
{
  static uint32_t last = 0;
  if (millis() - last > 1000)
  {
    last = millis();
    Serial.print("D0 edges=");
    Serial.print(cntD0);
    Serial.print(" (idle=");
    Serial.print(digitalRead(D0));
    Serial.print(")   D1 edges=");
    Serial.print(cntD1);
    Serial.print(" (idle=");
    Serial.print(digitalRead(D1));
    Serial.print(")   D3 edges=");
    Serial.print(cntD3);
    Serial.print(" (idle=");
    Serial.print(digitalRead(D3));
    Serial.println(")");
  }
}
