// MedBox - offline medication reminder with confirmation and local audit log.
// Demo mode compresses the schedule so the complete interaction can be seen
// in under a minute. Set DEMO_MODE to false for the 08:00 / 12:00 / 18:00 plan.

#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

const int RTC_ADDR = 0x68;
const int BUTTON_PIN = 4;
const int BUZZER_PIN = 8;
const int VIBRATE_PIN = 3;
const int SD_CS = 5;
const int LED_PIN = 15;

const bool DEMO_MODE = true;
const unsigned long DEMO_FIRST_DELAY_MS = 8000;
const unsigned long DEMO_INTERVAL_MS = 30000;
const unsigned long CONFIRM_TIMEOUT_MS = 30000;
const unsigned long RESULT_HOLD_MS = 5000;
const unsigned long LONG_PRESS_MS = 1200;
const unsigned long SNOOZE_MS = 300000;

const uint8_t DOSE_HOURS[3] = {8, 12, 18};
const uint8_t DOSE_MINUTES[3] = {0, 0, 0};

enum MedState { IDLE, DUE, SNOOZED, CONFIRMED, MISSED };
MedState state = IDLE;

bool sdOk = false;
bool rtcOk = false;
volatile bool buttonPressed = false;
volatile bool buttonReleased = false;
volatile unsigned long buttonPressedAt = 0;
unsigned long nextDemoDue = 0;
unsigned long stateSince = 0;
unsigned long lastAlarmPulse = 0;
int doseIndex = 0;
int lastScheduledSlot = -1;

void onButtonPress() {
  if (!buttonPressed) {
    buttonPressedAt = millis();
    buttonPressed = true;
  }
}

void onButtonRelease() {
  buttonReleased = true;
}

byte bcdToDec(byte value) {
  return (value >> 4) * 10 + (value & 0x0F);
}

bool readRtc(byte &hour, byte &minute, byte &second) {
  Wire.beginTransmission(RTC_ADDR);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) return false;
  if (Wire.requestFrom(RTC_ADDR, 3) != 3) return false;
  second = bcdToDec(Wire.read());
  minute = bcdToDec(Wire.read());
  hour = bcdToDec(Wire.read() & 0x3F);
  return true;
}

void drawScreen(const char *title, const char *line1, const char *line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(DEMO_MODE ? "MEDBOX / DEMO" : "MEDBOX / LOCAL");
  display.drawLine(0, 10, 127, 10, SSD1306_WHITE);
  display.setTextSize(2);
  display.setCursor(0, 18);
  display.println(title);
  display.setTextSize(1);
  display.setCursor(0, 44);
  display.println(line1);
  display.setCursor(0, 54);
  display.println(line2);
  display.display();
}

void logEvent(const char *event, int index) {
  if (!sdOk) return;
  byte hour = 0, minute = 0, second = 0;
  bool haveRtc = readRtc(hour, minute, second);
  File file = SD.open("/dose_log.csv", FILE_APPEND);
  if (!file) return;
  file.print(millis());
  file.print(',');
  if (haveRtc) {
    char timestamp[12];
    snprintf(timestamp, sizeof(timestamp), "%02u:%02u:%02u", hour, minute, second);
    file.print(timestamp);
  } else {
    file.print("no-rtc");
  }
  file.print(',');
  file.print(event);
  file.print(',');
  file.println(index);
  file.close();
}

void stopAlarm() {
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(VIBRATE_PIN, LOW);
}

void startDose(int index) {
  doseIndex = index;
  state = DUE;
  stateSince = millis();
  lastAlarmPulse = 0;
  digitalWrite(LED_PIN, HIGH);
  drawScreen("DOSE DUE", "Press the large button", "to confirm this dose");
  Serial.print("DUE dose=");
  Serial.println(doseIndex);
  logEvent("DUE", doseIndex);
}

void confirmDose() {
  stopAlarm();
  digitalWrite(LED_PIN, LOW);
  state = CONFIRMED;
  stateSince = millis();
  drawScreen("DOSE TAKEN", "Saved on this device", "No network needed");
  Serial.print("TAKEN dose=");
  Serial.println(doseIndex);
  logEvent("TAKEN", doseIndex);
}

void missDose() {
  stopAlarm();
  digitalWrite(LED_PIN, LOW);
  state = MISSED;
  stateSince = millis();
  drawScreen("MISSED", "Please take it now", "Event saved locally");
  Serial.print("MISSED dose=");
  Serial.println(doseIndex);
  logEvent("MISSED", doseIndex);
}

void snoozeDose() {
  stopAlarm();
  digitalWrite(LED_PIN, LOW);
  state = SNOOZED;
  stateSince = millis();
  drawScreen("SNOOZED", DEMO_MODE ? "Reminder in 10 sec" : "Reminder in 5 min",
             "Short press confirms");
  Serial.print("SNOOZE dose=");
  Serial.println(doseIndex);
  logEvent("SNOOZE", doseIndex);
}

int scheduledDoseNow(byte hour, byte minute) {
  for (int i = 0; i < 3; i++) {
    if (hour == DOSE_HOURS[i] && minute == DOSE_MINUTES[i]) return i;
  }
  return -1;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  pinMode(BUTTON_PIN, INPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonPress, RISING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_PIN), onButtonRelease, FALLING);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(VIBRATE_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  digitalWrite(VIBRATE_PIN, LOW);
  digitalWrite(LED_PIN, LOW);

  Wire.begin(19, 20);  // FireBeetle 2 ESP32-C6: SDA=19, SCL=20
  Wire.beginTransmission(RTC_ADDR);
  rtcOk = Wire.endTransmission() == 0;

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED not found");
  }

  SPI.begin(23, 21, 22, SD_CS);  // SCK, MISO, MOSI, CS
  sdOk = SD.begin(SD_CS);
  if (sdOk) {
    if (!SD.exists("/dose_log.csv")) {
      File file = SD.open("/dose_log.csv", FILE_WRITE);
      if (file) file.println("millis,time,event,dose_index");
    }
  }

  nextDemoDue = millis() + DEMO_FIRST_DELAY_MS;
  drawScreen("READY", rtcOk ? "RTC found" : "RTC not found",
             sdOk ? "SD logging ready" : "SD logging unavailable");
  Serial.print("MedBox ready rtc=");
  Serial.print(rtcOk ? "yes" : "no");
  Serial.print(" sd=");
  Serial.println(sdOk ? "yes" : "no");
}

void loop() {
  unsigned long now = millis();

  if (buttonReleased) {
    buttonReleased = false;
    unsigned long heldMs = millis() - buttonPressedAt;
    buttonPressed = false;
    if (state == DUE) {
      if (heldMs >= LONG_PRESS_MS) snoozeDose();
      else confirmDose();
    } else if (state == IDLE) {
      // A press while idle starts a test reminder, useful on the real bench.
      startDose(doseIndex);
    } else if (state == SNOOZED) {
      startDose(doseIndex);
    }
  }

  if (state == DUE) {
    if (now - lastAlarmPulse >= 1000) {
      lastAlarmPulse = now;
      // The selected Grove buzzer is active: a HIGH level sounds its 2.3 kHz resonator.
      digitalWrite(BUZZER_PIN, HIGH);
      digitalWrite(VIBRATE_PIN, HIGH);
      delay(80);
      digitalWrite(BUZZER_PIN, LOW);
      digitalWrite(VIBRATE_PIN, LOW);
    }
    if (now - stateSince >= CONFIRM_TIMEOUT_MS) missDose();
  } else if (state == SNOOZED) {
    if (now - stateSince >= (DEMO_MODE ? 10000UL : SNOOZE_MS)) startDose(doseIndex);
  } else if (state == CONFIRMED || state == MISSED) {
    if (now - stateSince >= RESULT_HOLD_MS) {
      state = IDLE;
      if (DEMO_MODE) {
        doseIndex++;
        nextDemoDue = now + DEMO_INTERVAL_MS;
      }
      drawScreen("NEXT DOSE", DEMO_MODE ? "Demo in 30 seconds" : "Schedule active",
                 "Button also starts a test");
    }
  } else if (DEMO_MODE) {
    if (now >= nextDemoDue) startDose(doseIndex);
  } else {
    static unsigned long lastClockCheck = 0;
    if (now - lastClockCheck >= 1000) {
      lastClockCheck = now;
      byte hour, minute, second;
      if (readRtc(hour, minute, second)) {
        int slot = scheduledDoseNow(hour, minute);
        if (slot >= 0 && slot != lastScheduledSlot) startDose(slot);
        lastScheduledSlot = slot;
      }
    }
  }

  delay(20);
}
