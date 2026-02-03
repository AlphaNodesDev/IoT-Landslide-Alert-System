#include <WiFi.h>
#include <Firebase_ESP_Client.h>
#include "addons/TokenHelper.h"
#include "addons/RTDBHelper.h"

// WiFi credentials
#define WIFI_SSID ""
#define WIFI_PASSWORD ""

// Firebase configuration
#define API_KEY ""
#define DATABASE_URL ""


// Device configuration
#define DEVICE_ID "ESP32_001"

// Sensor pins (SW420)
#define VIBRATION_ANALOG_PIN 34
#define VIBRATION_DIGITAL_PIN 25

// LED pins (your original pins)
#define LED1 2
#define LED2 4
#define LED3 5
#define LED4 18
#define LED5 19  

// Buzzer
#define BUZZER_PIN 23

// Thresholds (original logic for Firebase)
#define SPIKE_THRESHOLD 2500
#define AVERAGE_THRESHOLD 2000
#define SPIKE_COUNT_THRESHOLD 10
#define SPIKE_WINDOW_MS 10000

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

unsigned long lastUpdate = 0;
const unsigned long UPDATE_INTERVAL = 1000;

// Rolling average
const int AVERAGE_SAMPLES = 10;
int samples[AVERAGE_SAMPLES];
int sampleIndex = 0;
float rollingAverage = 0;

// Spike detection
int spikeCount = 0;
unsigned long spikeWindowStart = 0;

// LED peak-hold meter
int ledLevel = 0;
unsigned long lastDecay = 0;
const int DECAY_INTERVAL = 250;

// Status
bool landslideDetected = false;
String currentStatus = "normal";


// =================================================================
// LED + Buzzer Logic (NEW LED THRESHOLDS, OLD BUZZER BEHAVIOR)
// =================================================================
void updateIndicators(int analogValue, bool danger) {

  int newLevel = 0;

  // NEW realistic LED levels (DOES NOT affect Firebase logic!)
  if (analogValue > 30)  newLevel = 1;
  if (analogValue > 80)  newLevel = 2;
  if (analogValue > 150) newLevel = 3;
  if (analogValue > 300) newLevel = 4;
  if (analogValue > 500) newLevel = 5;

  // Peak-hold rise fast
  if (newLevel > ledLevel) ledLevel = newLevel;

  // Slow decay
  if (millis() - lastDecay > DECAY_INTERVAL) {
    lastDecay = millis();
    if (ledLevel > newLevel) ledLevel--;
  }

  // Light LEDs up to level
  digitalWrite(LED1, ledLevel >= 1);
  digitalWrite(LED2, ledLevel >= 2);
  digitalWrite(LED3, ledLevel >= 3);
  digitalWrite(LED4, ledLevel >= 4);
  digitalWrite(LED5, ledLevel >= 5);

  // Buzzer: use ORIGINAL logic
  if (danger) {
    tone(BUZZER_PIN, 1000);
  } else if (analogValue > SPIKE_THRESHOLD) {
    tone(BUZZER_PIN, 600);
    delay(60);
    noTone(BUZZER_PIN);
  } else {
    noTone(BUZZER_PIN);
  }
}



// =================================================================
// SETUP
// =================================================================
void setup() {
  Serial.begin(115200);

  pinMode(VIBRATION_ANALOG_PIN, INPUT);
  pinMode(VIBRATION_DIGITAL_PIN, INPUT);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);
  pinMode(LED5, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  for (int i = 0; i < AVERAGE_SAMPLES; i++) samples[i] = 0;

  connectToWiFi();
  initFirebase();
}



// =================================================================
// WIFI + FIREBASE
// =================================================================
void connectToWiFi() {
  Serial.print("Connecting to WiFi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println("\nConnected!");
}

void initFirebase() {
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  Firebase.signUp(&config, &auth, "", "");
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}



// =================================================================
// LOOP (OLD FIREBASE LOGIC PRESERVED 100%)
// =================================================================
void loop() {

  if (millis() - lastUpdate >= UPDATE_INTERVAL) {
    lastUpdate = millis();

    int analogValue = analogRead(VIBRATION_ANALOG_PIN);
    int digitalValue = digitalRead(VIBRATION_DIGITAL_PIN);

    // Rolling average
    samples[sampleIndex] = analogValue;
    sampleIndex = (sampleIndex + 1) % AVERAGE_SAMPLES;

    float sum = 0;
    for (int i = 0; i < AVERAGE_SAMPLES; i++) sum += samples[i];
    rollingAverage = sum / AVERAGE_SAMPLES;

    // Spike detection
    if (millis() - spikeWindowStart > SPIKE_WINDOW_MS) {
      spikeWindowStart = millis();
      spikeCount = 0;
    }
    if (analogValue > SPIKE_THRESHOLD) spikeCount++;

    // ORIGINAL Status logic
    landslideDetected = false;
    currentStatus = "normal";

    if (analogValue > SPIKE_THRESHOLD) currentStatus = "warning";
    if (rollingAverage > AVERAGE_THRESHOLD) { currentStatus = "danger"; landslideDetected = true; }
    if (spikeCount > SPIKE_COUNT_THRESHOLD) { currentStatus = "danger"; landslideDetected = true; }
    if (digitalValue == HIGH) { currentStatus = "danger"; landslideDetected = true; }

    // LED + buzzer (new behavior)
    updateIndicators(analogValue, landslideDetected);

    uploadToFirebase(analogValue, digitalValue);
  }
}



// =================================================================
// FIREBASE UPLOAD (OLD FORMAT EXACTLY)
// =================================================================
void uploadToFirebase(int analogValue, int digitalValue) {

  if (!Firebase.ready()) return;

  String path = "/devices/" DEVICE_ID;

  FirebaseJson json;
  json.set("vibration", analogValue);
  json.set("digital", digitalValue);
  json.set("average", rollingAverage);
  json.set("spikes", spikeCount);
  json.set("landslide", landslideDetected);
  json.set("status", currentStatus);
  json.set("lastUpdated", millis());

  Firebase.RTDB.setJSON(&fbdo, path.c_str(), &json);
}
