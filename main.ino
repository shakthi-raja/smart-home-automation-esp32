#include "secrets.h"

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// Network Credentials
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = WIFI_SSID;
char pass[] = WIFI_PASS;

// Hardware Pin Mapping
#define DHTPIN 4
const int LDR_PIN = 34;   // Light Sensor
const int PIR_PIN = 25;   // Motion Sensor
const int SOUND_PIN = 14; // Microphone Sensor
const int TRIG_PIN = 12;  // Ultrasonic Trigger
const int ECHO_PIN = 27;  // Ultrasonic Echo
const int BUZZER_PIN = 13;// Feedback Buzzer
const int LED_PIN = 2;    // LED Lighting Chain
const int RELAY_PIN = 5;  // Motor/Fan Relay

// System Objects & Variables
Adafruit_SSD1306 display(128, 64, &Wire, -1);
DHT dht(DHTPIN, DHT22);
BlynkTimer timer;

int fanMode = 2;        // 0:OFF, 1:ON, 2:AUTO
int lightMode = 2;      // 0:OFF, 1:ON, 2:AUTO
int tempThreshold = 30; // Adjustable via Blynk V5 Slider
float currentT = 0;
unsigned long lastSoundTime = 0;
unsigned long oledOffTime = 0;
const int OLED_TIMEOUT = 5000;

// Blynk Virtual Pin Listeners
BLYNK_WRITE(V1) { fanMode = param.asInt(); tone(BUZZER_PIN, 3000, 50); }
BLYNK_WRITE(V2) { lightMode = param.asInt(); tone(BUZZER_PIN, 3000, 50); }
BLYNK_WRITE(V5) { tempThreshold = param.asInt(); }

// Function to Sync Data to Blynk App
void sendSensorData() {
  currentT = dht.readTemperature();
  if (!isnan(currentT)) {
    Blynk.virtualWrite(V3, currentT); // Pushes Temp to App
  }
  // Sync modes to App (Useful if changed via Claps)
  Blynk.virtualWrite(V1, fanMode);
  Blynk.virtualWrite(V2, lightMode);
}

// Function to Refresh OLED Display
void updateDisplay() {
  if (millis() < oledOffTime) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(WHITE);
    display.setCursor(0,0);

    display.print("TEMP: "); display.print(currentT); display.print("/"); display.print(tempThreshold); display.println("C");
    display.print("PIR:  "); display.println(digitalRead(PIR_PIN) ? "MOVING" : "STILL");
    display.print("LDR:  "); display.println(digitalRead(LDR_PIN) ? "DARK" : "BRIGHT");
    display.println("--------------------");

    char* modes[] = {"OFF", "ON", "AUTO"};
    display.print("FAN MODE: "); display.println(modes[fanMode]);
    display.print("LED MODE: "); display.println(modes[lightMode]);

    display.display();
  } else {
    display.clearDisplay();
    display.display();
  }
}

void setup() {
  Serial.begin(115200);

  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { Serial.println("OLED Fail"); }
  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setCursor(0,10);
  display.println("SYSTEM BOOTING...");
  display.display();

  dht.begin();
  pinMode(LDR_PIN, INPUT);
  pinMode(PIR_PIN, INPUT);
  pinMode(SOUND_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH);
  digitalWrite(BUZZER_PIN, HIGH);

  display.println("CONNECTING WIFI...");
  display.display();
  Blynk.begin(auth, ssid, pass);

  display.println("CONNECTED!");
  display.display();
  delay(1000);

  // Setup Timers
  timer.setInterval(2000L, sendSensorData); // Sync App every 2s
  timer.setInterval(500L, updateDisplay);   // Refresh OLED every 0.5s
}

void loop() {
  Blynk.run();
  timer.run();

  // A. ULTRASONIC (Distance for OLED Wake-up)
  digitalWrite(TRIG_PIN, LOW); delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  int dist = duration * 0.034 / 2;

  if (dist > 0 && dist < 45) {
    oledOffTime = millis() + OLED_TIMEOUT;
  }

  // B. SOUND SENSOR (Filtered Double-Clap Logic)
  if (digitalRead(SOUND_PIN) == HIGH) {
    unsigned long now = millis();
    unsigned long diff = now - lastSoundTime;

    // Reject noise/echoes (must be > 200ms) and fit window (< 1.2s)
    if (diff > 200 && diff < 1200) {
      lightMode = (lightMode + 1) % 3;
      tone(BUZZER_PIN, 3500, 80);
      delay(500); // Block "ringing" noise
      lastSoundTime = 0;
    } else {
      lastSoundTime = now;
    }
  }

  // C. FAN CONTROL LOGIC (Relay)
  if (fanMode == 1) digitalWrite(RELAY_PIN, LOW);
  else if (fanMode == 0) digitalWrite(RELAY_PIN, HIGH);
  else { // AUTO MODE
    if (currentT > tempThreshold) digitalWrite(RELAY_PIN, LOW);
    else digitalWrite(RELAY_PIN, HIGH);
  }

  // D. LED CONTROL LOGIC (Chain)
  if (lightMode == 1) digitalWrite(LED_PIN, HIGH);
  else if (lightMode == 0) digitalWrite(LED_PIN, LOW);
  else { // AUTO MODE
    if (digitalRead(PIR_PIN) == HIGH && digitalRead(LDR_PIN) == HIGH) digitalWrite(LED_PIN, HIGH);
    else digitalWrite(LED_PIN, LOW);
  }
}
