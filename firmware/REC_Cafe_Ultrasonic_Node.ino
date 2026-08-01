/*
  REC Crowd Monitor — REC Cafe Sensing Node
  ------------------------------------------
  Hardware   : ESP32 Dev Board + HC-SR04 Ultrasonic Sensor (x2, dual-beam entry/exit)
  Location   : REC Cafe (single-doorway location)
  Method     : Ultrasonic entry/exit differential counting
  Data Sink  : Firebase Realtime Database (via HTTP REST API)

  How it works:
  1. Two ultrasonic sensors are placed a few centimeters apart at the doorway,
     one slightly ahead of the other in the direction of travel.
  2. Whichever sensor is triggered FIRST tells us the direction of movement:
       - Outer sensor first  -> person is ENTERING
       - Inner sensor first  -> person is EXITING
  3. The running occupancy count is updated accordingly and pushed to
     Firebase whenever it changes, along with a computed occupancy percentage
     and status label (Low / Moderate / High).

  NOTE: This is reference/demo firmware written to match the sensing logic
  described in the REC Crowd Monitor technical report. Replace WIFI_SSID,
  WIFI_PASSWORD, and FIREBASE_HOST/AUTH with your actual project credentials
  before flashing to real hardware.
*/

#include <WiFi.h>
#include <HTTPClient.h>

// ---------------- CONFIGURATION ----------------
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Firebase Realtime Database REST endpoint for this location
// Example: https://rec-crowd-monitor-default-rtdb.firebaseio.com/locations/rec_cafe.json
const char* FIREBASE_URL  = "https://YOUR_PROJECT.firebaseio.com/locations/rec_cafe.json";
const char* FIREBASE_AUTH = "YOUR_DATABASE_SECRET_OR_AUTH_TOKEN"; // optional, append as ?auth=

// Ultrasonic sensor pins (outer = entry side, inner = exit side)
const int TRIG_OUTER = 5;
const int ECHO_OUTER = 18;
const int TRIG_INNER = 19;
const int ECHO_INNER = 21;

// Detection tuning
const float DETECTION_DISTANCE_CM = 60.0;   // object closer than this = someone present
const unsigned long DEBOUNCE_MS   = 800;    // ignore repeat triggers within this window

// Location capacity (used to compute occupancy %)
const int LOCATION_MAX_CAPACITY = 40;       // estimated max comfortable headcount

// Thresholds for status classification
const int THRESHOLD_MODERATE_PERCENT = 40;  // >= this % => Moderate
const int THRESHOLD_HIGH_PERCENT     = 75;  // >= this % => High

// ---------------- STATE ----------------
int occupancyCount = 0;
unsigned long lastTriggerTime = 0;
int lastPushedCount = -1; // force first push on boot

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(TRIG_OUTER, OUTPUT);
  pinMode(ECHO_OUTER, INPUT);
  pinMode(TRIG_INNER, OUTPUT);
  pinMode(ECHO_INNER, INPUT);

  connectToWiFi();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  float distOuter = readDistanceCM(TRIG_OUTER, ECHO_OUTER);
  float distInner = readDistanceCM(TRIG_INNER, ECHO_INNER);

  bool outerTriggered = (distOuter > 0 && distOuter < DETECTION_DISTANCE_CM);
  bool innerTriggered = (distInner > 0 && distInner < DETECTION_DISTANCE_CM);

  unsigned long now = millis();
  if (now - lastTriggerTime > DEBOUNCE_MS) {
    if (outerTriggered && !innerTriggered) {
      // Outer sensor triggered first -> person entering
      occupancyCount++;
      lastTriggerTime = now;
      Serial.println("Entry detected. Count = " + String(occupancyCount));
    } else if (innerTriggered && !outerTriggered) {
      // Inner sensor triggered first -> person exiting
      occupancyCount = max(0, occupancyCount - 1);
      lastTriggerTime = now;
      Serial.println("Exit detected. Count = " + String(occupancyCount));
    }
  }

  // Push to Firebase only when the count actually changes (saves bandwidth)
  if (occupancyCount != lastPushedCount) {
    pushStatusToFirebase(occupancyCount);
    lastPushedCount = occupancyCount;
  }

  delay(150); // small polling delay
}

// ---------------- HELPERS ----------------

// Reads distance in cm from an HC-SR04 sensor on the given trig/echo pins
float readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // 30ms timeout (~5m range)
  if (duration == 0) return -1; // no echo received

  return (duration * 0.0343) / 2.0; // speed of sound conversion
}

// Connects to Wi-Fi, retrying until successful
void connectToWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi connected. IP: " + WiFi.localIP().toString());
}

// Classifies occupancy percentage into a status label
String classifyStatus(int percent) {
  if (percent >= THRESHOLD_HIGH_PERCENT) return "High";
  if (percent >= THRESHOLD_MODERATE_PERCENT) return "Moderate";
  return "Low";
}

// Pushes the current occupancy count/status to Firebase via HTTP PATCH
void pushStatusToFirebase(int count) {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  int occupancyPercent = min(100, (int)((count * 100.0) / LOCATION_MAX_CAPACITY));
  String status = classifyStatus(occupancyPercent);

  // Build JSON payload matching the schema used across all location nodes:
  // { occupancyPercent, statusLevel, lastUpdated }
  String payload = "{";
  payload += "\"occupancyPercent\":" + String(occupancyPercent) + ",";
  payload += "\"statusLevel\":\"" + status + "\",";
  payload += "\"rawCount\":" + String(count) + ",";
  payload += "\"lastUpdated\":" + String(millis());
  payload += "}";

  HTTPClient http;
  String url = String(FIREBASE_URL);
  if (strlen(FIREBASE_AUTH) > 0) {
    url += "?auth=" + String(FIREBASE_AUTH);
  }

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  int httpCode = http.PATCH(payload);

  Serial.println("Firebase push [" + String(httpCode) + "]: " + payload);
  http.end();
}
