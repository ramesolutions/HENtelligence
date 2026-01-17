/*
  Hentelligence - Smart Poultry Monitoring System
  
  Features:
  - Arduino IoT Cloud integration
  - Scheduled feeding (3x daily: 6 AM, 12 PM, 6 PM)
  - Scheduled lighting (6 PM - 10 PM)
  - BLE communication with Nano 33 BLE Sense for sound anomaly detection
  - Manual overrides via cloud dashboard
  
  Hardware:
  - ESP32 DevKit / ESP32-C3
  - MG995 Servo Motor (Feeder)
  - Relay Module (AC Lights)
  - Arduino Nano 33 BLE Sense (Sound Detection)
*/

#include "thingProperties.h"
#include <ESP32Servo.h>
#include <time.h>

// ==================== PIN DEFINITIONS ====================
#define SERVO_PIN 18
#define RELAY_PIN 19
#define SOUND_SENSOR_PIN 21  // Digital input from BLE Sense or sound sensor
#define STATUS_LED 2  // Built-in LED for status indication

// ==================== SERVO CONFIGURATION ====================
Servo feederServo;
#define SERVO_CLOSED_ANGLE 0
#define SERVO_FEEDING_ANGLE 180
#define SERVO_ROTATION_SPEED 60  // degrees per second (approximate for MG995)

// ==================== TIME CONFIGURATION ====================
const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 8 * 3600;  // GMT+8 for Philippines
const int daylightOffset_sec = 0;

// ==================== FEEDING SCHEDULE ====================
struct FeedingTime {
  int hour;
  int minute;
};

FeedingTime feedingSchedule[] = {
  {6, 0},   // 6:00 AM
  {12, 0},  // 12:00 PM
  {18, 0}   // 6:00 PM
};

const int FEEDING_COUNT = 3;
bool feedingCompleted[FEEDING_COUNT] = {false, false, false};

// ==================== LIGHTING SCHEDULE ====================
#define LIGHT_ON_HOUR 18   // 6:00 PM
#define LIGHT_ON_MINUTE 0
#define LIGHT_OFF_HOUR 22  // 10:00 PM
#define LIGHT_OFF_MINUTE 0

// ==================== STATE VARIABLES ====================
unsigned long lastFeedingTime = 0;
unsigned long lastTimeSync = 0;
unsigned long lastSoundCheck = 0;
const unsigned long TIME_SYNC_INTERVAL = 3600000; // Sync time every hour
const unsigned long SOUND_CHECK_INTERVAL = 1000;  // Check sound sensor every 1 second

bool manualFeedingInProgress = false;
bool lastSoundState = LOW;  // Previous state of sound sensor
String lastAnomalyTime = "";

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);
  delay(1500);
  
  Serial.println("=== Hentelligence System Starting ===");
  
  // Initialize pins
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(STATUS_LED, OUTPUT);
  pinMode(SOUND_SENSOR_PIN, INPUT);  // Sound sensor input
  digitalWrite(RELAY_PIN, LOW);  // Lights OFF initially
  digitalWrite(STATUS_LED, LOW);
  
  // Initialize servo
  ESP32PWM::allocateTimer(0);
  ESP32PWM::allocateTimer(1);
  ESP32PWM::allocateTimer(2);
  ESP32PWM::allocateTimer(3);
  feederServo.setPeriodHertz(50);
  feederServo.attach(SERVO_PIN, 500, 2400);
  feederServo.write(SERVO_CLOSED_ANGLE);
  delay(500);
  
  // Initialize Arduino IoT Cloud properties
  initProperties();
  
  // Connect to Arduino IoT Cloud
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
  
  // Wait for cloud connection
  Serial.println("Connecting to Arduino IoT Cloud...");
  while (ArduinoCloud.connected() != 1) {
    ArduinoCloud.update();
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nCloud Connected!");
  
  // Initialize NTP time
  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
  Serial.println("Waiting for NTP time sync...");
  while (!getLocalTime()) {
    delay(1000);
    Serial.print(".");
  }
  Serial.println("\nTime synchronized!");
  printLocalTime();
  
  // Initialize cloud variables
  cloudFeedingStatus = "Idle";
  cloudLightStatus = false;
  cloudLastFeedingTime = "Never";
  cloudSoundStatus = "NORMAL";
  cloudAnomalyAlert = false;
  cloudLastAnomalyTime = "Never";
  
  Serial.println("=== System Ready ===");
  blinkStatusLED(3, 200);
}

// ==================== MAIN LOOP ====================
void loop() {
  ArduinoCloud.update();
  
  // Resync time periodically
  if (millis() - lastTimeSync > TIME_SYNC_INTERVAL) {
    configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);
    lastTimeSync = millis();
  }
  
  // Check sound sensor periodically
  if (millis() - lastSoundCheck > SOUND_CHECK_INTERVAL) {
    checkSoundSensor();
    lastSoundCheck = millis();
  }
  
  // Check scheduled feeding
  checkScheduledFeeding();
  
  // Check scheduled lighting
  checkScheduledLighting();
  
  // Handle manual feeding from cloud
  if (cloudManualFeed && !manualFeedingInProgress) {
    performFeeding(cloudFeedingDuration);
    cloudManualFeed = false;  // Reset trigger
  }
  
  delay(100);  // Small delay to prevent watchdog issues
}

// ==================== FEEDING FUNCTIONS ====================
void checkScheduledFeeding() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time for feeding check");
    return;
  }
  
  int currentHour = timeinfo.tm_hour;
  int currentMinute = timeinfo.tm_min;
  
  // Check each feeding time
  for (int i = 0; i < FEEDING_COUNT; i++) {
    if (currentHour == feedingSchedule[i].hour && 
        currentMinute == feedingSchedule[i].minute && 
        !feedingCompleted[i]) {
      
      Serial.printf("Scheduled feeding #%d triggered\n", i + 1);
      performFeeding(cloudFeedingDuration);
      feedingCompleted[i] = true;
    }
    
    // Reset completion flag after the feeding window passes
    if (currentHour == feedingSchedule[i].hour && currentMinute > feedingSchedule[i].minute + 1) {
      // Do nothing, already completed
    } else if (currentHour > feedingSchedule[i].hour || 
               (currentHour == 0 && feedingSchedule[i].hour == 23)) {
      feedingCompleted[i] = false;  // Reset for next day
    }
  }
}

void performFeeding(int durationSeconds) {
  manualFeedingInProgress = true;
  cloudFeedingStatus = "Feeding...";
  
  Serial.printf("Starting feeding cycle for %d seconds\n", durationSeconds);
  
  // Calculate rotation time based on servo speed
  int totalRotationTime = (abs(SERVO_FEEDING_ANGLE - SERVO_CLOSED_ANGLE) * 1000) / SERVO_ROTATION_SPEED;
  
  // Open feeder (rotate auger)
  feederServo.write(SERVO_FEEDING_ANGLE);
  digitalWrite(STATUS_LED, HIGH);
  delay(totalRotationTime);
  
  // Keep feeding for specified duration
  unsigned long feedingStart = millis();
  while (millis() - feedingStart < (durationSeconds * 1000)) {
    ArduinoCloud.update();  // Keep cloud connection alive
    delay(100);
  }
  
  // Close feeder
  feederServo.write(SERVO_CLOSED_ANGLE);
  digitalWrite(STATUS_LED, LOW);
  delay(totalRotationTime);
  
  // Update cloud variables
  cloudFeedingStatus = "Idle";
  lastFeedingTime = millis();
  updateLastFeedingTime();
  
  Serial.println("Feeding cycle completed");
  manualFeedingInProgress = false;
}

// ==================== LIGHTING FUNCTIONS ====================
void checkScheduledLighting() {
  if (cloudManualLightOverride) {
    // Manual override is active, don't auto-control
    return;
  }
  
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time for lighting check");
    return;
  }
  
  int currentHour = timeinfo.tm_hour;
  int currentMinute = timeinfo.tm_min;
  int currentTimeInMinutes = currentHour * 60 + currentMinute;
  int lightOnTime = LIGHT_ON_HOUR * 60 + LIGHT_ON_MINUTE;
  int lightOffTime = LIGHT_OFF_HOUR * 60 + LIGHT_OFF_MINUTE;
  
  bool shouldLightBeOn = (currentTimeInMinutes >= lightOnTime && currentTimeInMinutes < lightOffTime);
  
  if (shouldLightBeOn && !cloudLightStatus) {
    setLight(true);
    Serial.println("Scheduled light ON");
  } else if (!shouldLightBeOn && cloudLightStatus) {
    setLight(false);
    Serial.println("Scheduled light OFF");
  }
}

void setLight(bool state) {
  digitalWrite(RELAY_PIN, state ? HIGH : LOW);
  cloudLightStatus = state;
}

// ==================== SOUND SENSOR FUNCTIONS ====================
void checkSoundSensor() {
  // Read digital input from sound sensor
  // Expected: LOW = NORMAL, HIGH = ANOMALY
  bool currentSoundState = digitalRead(SOUND_SENSOR_PIN);
  
  // Detect rising edge (transition from NORMAL to ANOMALY)
  if (currentSoundState == HIGH && lastSoundState == LOW) {
    handleSoundAnomaly();
  }
  
  // Update cloud status based on current state
  if (currentSoundState == HIGH) {
    cloudSoundStatus = "ANOMALY";
  } else {
    cloudSoundStatus = "NORMAL";
    // Clear alert when sound returns to normal
    if (cloudAnomalyAlert) {
      Serial.println("Sound returned to normal");
    }
  }
  
  lastSoundState = currentSoundState;
}

void handleSoundAnomaly() {
  Serial.println("⚠️ SOUND ANOMALY DETECTED!");
  
  // Update timestamp
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    char timeString[30];
    strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", &timeinfo);
    lastAnomalyTime = String(timeString);
    cloudLastAnomalyTime = lastAnomalyTime;
  }
  
  // Trigger alert (visual indication)
  blinkStatusLED(5, 100);
  
  // Set cloud alert flag
  cloudAnomalyAlert = true;
  
  // Log to serial for debugging
  Serial.printf("Anomaly logged at: %s\n", lastAnomalyTime.c_str());
}

// ==================== UTILITY FUNCTIONS ====================
bool getLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    return false;
  }
  return true;
}

void printLocalTime() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    Serial.println("Failed to obtain time");
    return;
  }
  Serial.println(&timeinfo, "Current time: %A, %B %d %Y %H:%M:%S");
}

void updateLastFeedingTime() {
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    char timeString[30];
    strftime(timeString, sizeof(timeString), "%Y-%m-%d %H:%M:%S", &timeinfo);
    cloudLastFeedingTime = String(timeString);
  }
}

void blinkStatusLED(int times, int delayMs) {
  for (int i = 0; i < times; i++) {
    digitalWrite(STATUS_LED, HIGH);
    delay(delayMs);
    digitalWrite(STATUS_LED, LOW);
    delay(delayMs);
  }
}

// ==================== CLOUD CALLBACK FUNCTIONS ====================
// These will be defined in thingProperties.h

void onCloudManualFeedChange() {
  // Handled in main loop
}

void onCloudFeedingDurationChange() {
  Serial.printf("Feeding duration changed to: %d seconds\n", cloudFeedingDuration);
}

void onCloudManualLightOverrideChange() {
  if (cloudManualLightOverride) {
    Serial.println("Manual light override enabled");
    setLight(cloudLightStatus);
  } else {
    Serial.println("Manual light override disabled - reverting to schedule");
  }
}

void onCloudLightStatusChange() {
  if (cloudManualLightOverride) {
    setLight(cloudLightStatus);
    Serial.printf("Manual light control: %s\n", cloudLightStatus ? "ON" : "OFF");
  }
}

void onCloudAnomalyAlertChange() {
  // User can acknowledge/clear alert from dashboard
  if (!cloudAnomalyAlert) {
    Serial.println("Anomaly alert acknowledged by user");
  }
}
