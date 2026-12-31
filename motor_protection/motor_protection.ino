/*
  Automatic Motor Protection and Cooling System (Arduino Nano)

  Protects a 5 V DC motor against over-voltage, under-voltage,
  over-temperature and over-current, and controls a cooling fan.
*/

#include <Wire.h>

// ---- VOLTAGE CALIBRATION ----
// To recalibrate: new CAL_ADC = CAL_ADC x (LCD volts) / (multimeter volts)
const int CAL_MAINS = 230;
const int CAL_ADC   = 490;

// ---- NTC SENSOR ----
const float NTC_R25  = 10000;  // NTC resistance at 25 C (ohm)
const float NTC_B    = 3950;   // NTC B value
const float R_BOTTOM = 2200;   // resistor from A1 to GND (ohm)

// ---- TEMPERATURE LIMITS (deg C) ----
const int FAN_ON = 45, FAN_OFF = 43, OT_TRIP = 65, OT_RESET = 62;

// ---- VOLTAGE AND CURRENT LIMITS ----
const int OV_TRIP = 250, OV_CLEAR = 245, UV_TRIP = 200, UV_CLEAR = 205;
const int SC_LIMIT = 15;    // current limit (about 0.33 A)

// ---- PINS ----
const byte LED_OV = 2, LED_UV = 3, LED_OT = 4, LED_SC = 5, LED_FAN = 6;
const byte BTN = 7, RELAY = 8, FAN = 9, BUZ = 10;
// BTN is an optional reset button from D7 to GND (not in the circuit diagram).
// Without it, switch the power off and on to clear an over-current trip.
const byte RELAY_ON = LOW;  // use HIGH if relay works in reverse

bool ov = false, uv = false, ot = false, sc = false, fan = false, motor = false;
unsigned long startTime = 0, okSince = 0, lcdTime = 0;
byte scCount = 0, lcdAddr = 0x27;

// ---- 16x2 I2C LCD (PCF8574 backpack) ----
void lcdRaw(byte v) {
  Wire.beginTransmission(lcdAddr);
  Wire.write(v | 0x08);
  Wire.endTransmission();
}

void lcdNibble(byte n, byte rs) {
  byte v = (n << 4) | rs;
  lcdRaw(v | 0x04);
  delayMicroseconds(1);
  lcdRaw(v);
  delayMicroseconds(50);
}

void lcdSend(byte b, byte rs) {
  lcdNibble(b >> 4, rs);
  lcdNibble(b & 0x0F, rs);
}

void lcdCmd(byte c) {
  lcdSend(c, 0);
  delay(2);
}

void lcdInit() {
  Wire.beginTransmission(lcdAddr);
  if (Wire.endTransmission() != 0) lcdAddr = 0x3F;
  delay(50);
  lcdNibble(3, 0); delay(5);
  lcdNibble(3, 0); delay(5);
  lcdNibble(3, 0); delay(1);
  lcdNibble(2, 0);
  lcdCmd(0x28);
  lcdCmd(0x0C);
  lcdCmd(0x06);
  lcdCmd(0x01);
}

void lcdLine(byte row, const char *s) {  // prints and pads to 16 chars
  lcdCmd(row ? 0xC0 : 0x80);
  for (byte i = 0; i < 16; i++) lcdSend(*s ? *s++ : ' ', 1);
}

// ---- SENSORS ----
int readAvg(byte pin) {
  analogRead(pin);  // let ADC settle
  long s = 0;
  for (byte i = 0; i < 16; i++) s += analogRead(pin);
  return s / 16;
}

int readMains() {  // average over 2 mains cycles (40 ms)
  analogRead(A0);
  long s = 0;
  int n = 0;
  unsigned long t = millis();
  while (millis() - t < 40) {
    s += analogRead(A0);
    n++;
  }
  return s / n;
}

int ntcTemp(int vt) {  // ADC value to deg C
  float r = R_BOTTOM * (1023.0 - vt) / vt;
  float k = 1.0 / (1.0 / 298.15 + log(r / NTC_R25) / NTC_B);
  return round(k - 273.15);
}

// ---- OUTPUTS ----
void setMotor(bool on) {
  if (on && !motor) startTime = millis();
  motor = on;
  digitalWrite(RELAY, on ? RELAY_ON : !RELAY_ON);
}

void showLCD(int mains, int temp, bool sensorBad, int is) {
  char a[17], b[17];
  // motor current in mA (0.22 ohm sense resistor, 5 V ADC reference)
  int mA = (long)is * 500000L / 22506L;
  int amp = mA / 1000, dec = (mA % 1000) / 10;

  if (sensorBad)
    snprintf(a, sizeof(a), "%3dV       %d.%02dA", mains, amp, dec);
  else
    snprintf(a, sizeof(a), "%3dV %3d%cC %d.%02dA", mains, temp, 223, amp, dec);

  const char *st = sc ? "SHORT/OVERLOAD" :
                   ot ? "OVER TEMP" :
                   ov ? "HIGH VOLTAGE" :
                   uv ? "LOW VOLTAGE" :
                   !motor ? "PLEASE WAIT" :
                   fan ? "MOTOR ON FAN ON" : "MOTOR ON";
  if (sensorBad) st = "SENSOR FAULT";
  snprintf(b, sizeof(b), "%s", st);
  lcdLine(0, a);
  lcdLine(1, b);
}

void setup() {
  for (byte p = LED_OV; p <= LED_FAN; p++) pinMode(p, OUTPUT);
  digitalWrite(RELAY, !RELAY_ON);  // keep relay OFF at start
  pinMode(RELAY, OUTPUT);
  pinMode(FAN, OUTPUT);
  pinMode(BUZ, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
  Wire.begin();
  Wire.setWireTimeout(3000, true);  // do not hang on motor noise
  lcdInit();
  lcdLine(0, "MOTOR PROTECTION");
  lcdLine(1, "STARTING...");
  delay(2000);
  okSince = millis();
}

void loop() {
  int adc = readMains(), vt = readAvg(A1), is = readAvg(A2);
  int mains = (long)adc * CAL_MAINS / CAL_ADC;

  // Voltage protection
  if (mains > OV_TRIP) ov = true;
  else if (mains < OV_CLEAR) ov = false;
  if (mains < UV_TRIP) uv = true;
  else if (mains > UV_CLEAR) uv = false;

  // Temperature and cooling
  bool sensorBad = (vt < 20 || vt > 1000);
  int temp = sensorBad ? 0 : ntcTemp(vt);
  if (temp >= FAN_ON) fan = true;
  else if (temp <= FAN_OFF) fan = false;
  if (sensorBad) fan = true;
  if (temp >= OT_TRIP || sensorBad) ot = true;
  else if (temp < OT_RESET) ot = false;  // auto restart after cooling

  // Overcurrent protection
  if (motor && millis() - startTime > 500 && is > SC_LIMIT) scCount++;
  else scCount = 0;
  if (scCount >= 2) sc = true;  // latched

  // Optional reset button (for over-current only)
  static bool lastBtn = HIGH;
  bool btnNow = digitalRead(BTN);
  if (lastBtn == HIGH && btnNow == LOW) {
    if (!motor && sc && is <= SC_LIMIT) sc = false;
  }
  lastBtn = btnNow;

  // Outputs
  bool fault = ov || uv || ot || sc;
  if (fault) {
    setMotor(false);
    okSince = millis();
  } else if (millis() - okSince > 3000) {
    setMotor(true);
  }

  digitalWrite(FAN, fan);
  digitalWrite(LED_FAN, fan);
  digitalWrite(LED_OV, ov);
  digitalWrite(LED_UV, uv);
  digitalWrite(LED_OT, ot);
  digitalWrite(LED_SC, sc);
  digitalWrite(BUZ, fault);

  if (millis() - lcdTime > 400) {
    lcdTime = millis();
    showLCD(mains, temp, sensorBad, is);
  }
  delay(10);
}
