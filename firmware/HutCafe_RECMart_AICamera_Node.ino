/*
  REC Crowd Monitor — Hut Cafe / REC Mart Sensing Node
  ------------------------------------------------------
  Hardware   : ESP32-CAM Module
  Location   : Hut Cafe, REC Mart (open, multi-access locations)
  Method     : AI-based direct occupancy counting (on-device person detection)
  Data Sink  : Firebase Realtime Database (via HTTP REST API)

  Why this method (see technical report, Section 4.4):
  Hut Cafe and REC Mart are open spaces with multiple entry/exit paths, so a
  simple entry/exit differential counter (like the one used at REC Cafe)
  would drift over time. Instead, this node periodically captures a camera
  frame and runs an on-device person-detection model directly on it,
  counting how many people are ACTUALLY PRESENT in that frame — this avoids
  entry/exit ambiguity entirely and self-corrects every cycle.

  NOTE: This is reference/demo firmware written to match the sensing logic
  described in the REC Crowd Monitor technical report. The person-detection
  step (runPersonDetectionModel) is written as a clearly-marked placeholder —
  in a real deployment this would call a quantized TensorFlow Lite Micro
  model (e.g. a lightweight MobileNet-SSD / YOLO-nano person detector)
  running on the captured frame buffer. Swap in your trained model's
  inference call there; the rest of the pipeline (capture -> count ->
  classify -> push to Firebase) does not need to change.

  Set LOCATION_ID to "hut_cafe" or "rec_mart" depending on which physical
  node you are flashing.
*/

#include "esp_camera.h"
#include <WiFi.h>
#include <HTTPClient.h>

// ---------------- CONFIGURATION ----------------
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Set this to "hut_cafe" or "rec_mart" for the node you are flashing
const char* LOCATION_ID   = "hut_cafe";

// Firebase Realtime Database REST endpoint, built dynamically from LOCATION_ID
// Example: https://YOUR_PROJECT.firebaseio.com/locations/hut_cafe.json
const char* FIREBASE_BASE_URL = "https://YOUR_PROJECT.firebaseio.com/locations/";
const char* FIREBASE_AUTH     = "YOUR_DATABASE_SECRET_OR_AUTH_TOKEN"; // optional

// How often to capture a frame and re-evaluate occupancy
const unsigned long CAPTURE_INTERVAL_MS = 2500; // 2.5s, within the 2-3s target in the report

// Location capacity (used to compute occupancy %) — open spaces hold more people
const int LOCATION_MAX_CAPACITY = 80;

// Thresholds for status classification
const int THRESHOLD_MODERATE_PERCENT = 40;
const int THRESHOLD_HIGH_PERCENT     = 75;

// ---------------- CAMERA PIN CONFIG (AI-Thinker ESP32-CAM module) ----------------
#define PWDN_GPIO_NUM  32
#define RESET_GPIO_NUM -1
#define XCLK_GPIO_NUM   0
#define SIOD_GPIO_NUM  26
#define SIOC_GPIO_NUM  27
#define Y9_GPIO_NUM    35
#define Y8_GPIO_NUM    34
#define Y7_GPIO_NUM    39
#define Y6_GPIO_NUM    36
#define Y5_GPIO_NUM    21
#define Y4_GPIO_NUM    19
#define Y3_GPIO_NUM    18
#define Y2_GPIO_NUM     5
#define VSYNC_GPIO_NUM 25
#define HREF_GPIO_NUM  23
#define PCLK_GPIO_NUM  22

// ---------------- STATE ----------------
unsigned long lastCaptureTime = 0;
int lastPushedCount = -1;

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);
  initCamera();
  connectToWiFi();
}

// ---------------- MAIN LOOP ----------------
void loop() {
  unsigned long now = millis();
  if (now - lastCaptureTime >= CAPTURE_INTERVAL_MS) {
    lastCaptureTime = now;

    camera_fb_t* frame = esp_camera_fb_get();
    if (!frame) {
      Serial.println("Camera capture failed, skipping this cycle.");
      return;
    }

    int detectedCount = runPersonDetectionModel(frame);
    esp_camera_fb_return(frame); // release frame buffer back to the driver

    Serial.println("Detected people in frame: " + String(detectedCount));

    if (detectedCount != lastPushedCount) {
      pushStatusToFirebase(detectedCount);
      lastPushedCount = detectedCount;
    }
  }
}

// ---------------- HELPERS ----------------

// Initializes the ESP32-CAM hardware
void initCamera() {
  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer   = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG;
  config.frame_size = FRAMESIZE_QVGA;   // 320x240 — good balance of detail vs. inference speed
  config.jpeg_quality = 12;
  config.fb_count = 1;

  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x\n", err);
  }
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

/*
  PLACEHOLDER: On-device AI person-detection inference.

  In production this would:
    1. Preprocess `frame->buf` (JPEG bytes) into the tensor format expected
       by a quantized TFLite Micro model (resize, normalize, etc.).
    2. Run inference using a lightweight person-detection model
       (e.g. MobileNet-SSD or a YOLO-nano variant exported for microcontrollers).
    3. Parse the model's output boxes/scores and count how many detections
       exceed the confidence threshold for the "person" class.

  This placeholder instead returns a simple simulated count so the rest of
  the pipeline (capture -> classify -> push) can be demonstrated end-to-end
  without a trained model on hand. Replace this function's body with the
  real inference call when the model is integrated.
*/
int runPersonDetectionModel(camera_fb_t* frame) {
  // --- Replace below with real TFLite Micro inference ---
  int simulatedCount = random(0, 25); // demo placeholder only
  return simulatedCount;
  // --------------------------------------------------------
}

// Classifies occupancy percentage into a status label
String classifyStatus(int percent) {
  if (percent >= THRESHOLD_HIGH_PERCENT) return "High";
  if (percent >= THRESHOLD_MODERATE_PERCENT) return "Moderate";
  return "Low";
}

// Pushes the current detected occupancy count/status to Firebase via HTTP PATCH
void pushStatusToFirebase(int count) {
  if (WiFi.status() != WL_CONNECTED) {
    connectToWiFi();
  }

  int occupancyPercent = min(100, (int)((count * 100.0) / LOCATION_MAX_CAPACITY));
  String status = classifyStatus(occupancyPercent);

  String payload = "{";
  payload += "\"occupancyPercent\":" + String(occupancyPercent) + ",";
  payload += "\"statusLevel\":\"" + status + "\",";
  payload += "\"rawCount\":" + String(count) + ",";
  payload += "\"lastUpdated\":" + String(millis());
  payload += "}";

  HTTPClient http;
  String url = String(FIREBASE_BASE_URL) + String(LOCATION_ID) + ".json";
  if (strlen(FIREBASE_AUTH) > 0) {
    url += "?auth=" + String(FIREBASE_AUTH);
  }

  http.begin(url);
  http.addHeader("Content-Type", "application/json");
  int httpCode = http.PATCH(payload);

  Serial.println("Firebase push [" + String(httpCode) + "] (" + String(LOCATION_ID) + "): " + payload);
  http.end();
}
