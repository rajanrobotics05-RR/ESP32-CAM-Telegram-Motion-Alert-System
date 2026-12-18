
#include "esp_camera.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>

// ---------------- Wi-Fi Credentials ----------------
const char* WIFI_SSID = "YOUR_WIFI_NAME";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// ---------------- Telegram Credentials ----------------
const char* BOT_TOKEN = "YOUR_TELEGRAM_BOT_TOKEN";
const char* CHAT_ID = "YOUR_TELEGRAM_CHAT_ID";

// ---------------- AI Thinker ESP32-CAM Pin Mapping ----------------
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27

#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5

#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22

// ---------------- Project Pins ----------------
#define PIR_PIN 13
#define FLASH_LED_PIN 4

// ---------------- Timing ----------------
const unsigned long PIR_WARMUP_TIME = 30000;
const unsigned long MOTION_COOLDOWN = 15000;

unsigned long bootTime = 0;
unsigned long lastAlertTime = 0;

bool previousMotionState = false;

// ---------------- Camera Initialization ----------------
bool initializeCamera() {

  camera_config_t config = {};

  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;

  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;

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

  if (psramFound()) {
    config.frame_size = FRAMESIZE_VGA;
    config.jpeg_quality = 12;
    config.fb_count = 2;
  } else {
    config.frame_size = FRAMESIZE_QVGA;
    config.jpeg_quality = 15;
    config.fb_count = 1;
  }

  esp_err_t result = esp_camera_init(&config);

  if (result != ESP_OK) {
    Serial.printf("Camera initialization failed: 0x%x\n", result);
    return false;
  }

  Serial.println("Camera initialized successfully");
  return true;
}

// ---------------- Connect to Wi-Fi ----------------
bool connectWiFi() {

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to Wi-Fi");

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("Wi-Fi connected");
    Serial.print("IP address: ");
    Serial.println(WiFi.localIP());
    return true;
  }

  Serial.println("Wi-Fi connection failed");
  return false;
}

// ---------------- Send Photo to Telegram ----------------
bool sendPhotoToTelegram(camera_fb_t* fb) {

  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi disconnected");
    return false;
  }

  WiFiClientSecure client;

  // Prototype setting. See security note below.
  client.setInsecure();
  client.setTimeout(15000);

  Serial.println("Connecting to Telegram...");

  if (!client.connect("api.telegram.org", 443)) {
    Serial.println("Telegram connection failed");
    return false;
  }

  String boundary = "----RajanRoboticsBoundary7MA4YWxk";

  String url = "/bot";
  url += BOT_TOKEN;
  url += "/sendPhoto";

  String prefix = "--" + boundary + "\r\n";
  prefix += "Content-Disposition: form-data; name=\"chat_id\"\r\n\r\n";
  prefix += CHAT_ID;
  prefix += "\r\n";

  prefix += "--" + boundary + "\r\n";
  prefix += "Content-Disposition: form-data; name=\"caption\"\r\n\r\n";
  prefix += "Motion detected - Rajan Robotics ESP32-CAM";
  prefix += "\r\n";

  prefix += "--" + boundary + "\r\n";
  prefix += "Content-Disposition: form-data; name=\"photo\"; filename=\"motion.jpg\"\r\n";
  prefix += "Content-Type: image/jpeg\r\n\r\n";

  String suffix = "\r\n--" + boundary + "--\r\n";

  size_t contentLength =
    prefix.length() + fb->len + suffix.length();

  client.print("POST " + url + " HTTP/1.1\r\n");
  client.print("Host: api.telegram.org\r\n");
  client.print("Content-Type: multipart/form-data; boundary=" + boundary + "\r\n");
  client.print("Content-Length: " + String(contentLength) + "\r\n");
  client.print("Connection: close\r\n\r\n");

  // Send multipart prefix
  client.write(
    (const uint8_t*)prefix.c_str(),
    prefix.length()
  );

  // Send JPEG data
  size_t sent = 0;

  while (sent < fb->len) {

    size_t remaining = fb->len - sent;
    size_t chunkSize = remaining > 1024 ? 1024 : remaining;

    size_t written = client.write(
      fb->buf + sent,
      chunkSize
    );

    if (written == 0) {
      Serial.println("Image upload interrupted");
      client.stop();
      return false;
    }

    sent += written;
  }

  // Send multipart suffix
  client.write(
    (const uint8_t*)suffix.c_str(),
    suffix.length()
  );

  // Read HTTP response
  String statusLine = client.readStringUntil('\n');
  statusLine.trim();

  Serial.print("Telegram HTTP response: ");
  Serial.println(statusLine);

  // Read headers
  while (client.connected()) {
    String header = client.readStringUntil('\n');

    if (header == "\r" || header.length() == 0) {
      break;
    }
  }

  // Read response body
  String responseBody = client.readString();

  client.stop();

  Serial.println("Telegram response body:");
  Serial.println(responseBody);

  bool success =
    statusLine.indexOf("200") >= 0 &&
    responseBody.indexOf("\"ok\":true") >= 0;

  if (success) {
    Serial.println("Telegram photo sent successfully");
  } else {
    Serial.println("Telegram photo sending failed");
  }

  return success;
}

// ---------------- Capture and Send ----------------
bool captureAndSendPhoto() {

  Serial.println("Capturing motion image...");

  digitalWrite(FLASH_LED_PIN, HIGH);
  delay(150);

  camera_fb_t* fb = esp_camera_fb_get();

  digitalWrite(FLASH_LED_PIN, LOW);

  if (!fb) {
    Serial.println("Camera capture failed");
    return false;
  }

  if (fb->format != PIXFORMAT_JPEG) {
    Serial.println("Captured frame is not JPEG");
    esp_camera_fb_return(fb);
    return false;
  }

  Serial.print("Image size: ");
  Serial.print(fb->len);
  Serial.println(" bytes");

  bool result = sendPhotoToTelegram(fb);

  // Return camera buffer only after upload is complete.
  esp_camera_fb_return(fb);

  return result;
}

// ---------------- Setup ----------------
void setup() {

  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("RAJAN ROBOTICS");
  Serial.println("ESP32-CAM Telegram Motion Alert");

  pinMode(PIR_PIN, INPUT);
  pinMode(FLASH_LED_PIN, OUTPUT);

  digitalWrite(FLASH_LED_PIN, LOW);

  if (!initializeCamera()) {
    Serial.println("Camera initialization failed. Restart required.");
    while (true) {
      delay(1000);
    }
  }

  if (!connectWiFi()) {
    Serial.println("Check Wi-Fi credentials and restart.");
    while (true) {
      delay(1000);
    }
  }

  bootTime = millis();

  Serial.println("PIR sensor warm-up started");
  Serial.println("Allow 30 seconds for stabilization");
}

// ---------------- Main Loop ----------------
void loop() {

  // Wait for PIR sensor stabilization.
  if (millis() - bootTime < PIR_WARMUP_TIME) {
    delay(100);
    return;
  }

  bool motionDetected = digitalRead(PIR_PIN) == HIGH;

  // Trigger only on a new motion event.
  if (motionDetected && !previousMotionState) {

    Serial.println("Motion detected!");

    if (lastAlertTime == 0 ||
        millis() - lastAlertTime >= MOTION_COOLDOWN) {

      bool sent = captureAndSendPhoto();

      if (sent) {
        lastAlertTime = millis();
      }
    } else {
      Serial.println("Motion alert cooldown active");
    }
  }

  previousMotionState = motionDetected;

  // Retry Wi-Fi if connection is lost.
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("Wi-Fi lost. Reconnecting...");
    WiFi.reconnect();
    delay(500);
  }

  delay(50);
}
