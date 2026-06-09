// 1. Setup your Blynk Credentials here
#define BLYNK_TEMPLATE_ID "TMPL36do6QPLu"
#define BLYNK_TEMPLATE_NAME "Room Automation"
#define BLYNK_AUTH_TOKEN "xmQE2c-5V5077G_WrAUdXradT1dK_OfJ"   // Replace with your Auth Token

#define BLYNK_PRINT Serial
#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

// 2. Wi-Fi Configuration for Wokwi Simulation
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Wokwi-GUEST"; // Wokwi's open virtual Wi-Fi
char pass[] = "";             // No password required on Wokwi

// Pin Declarations
#define LIGHT_PIN 4
#define STEP_PIN 12
#define DIR_PIN 14

// State Variables
int fanState = 0;
unsigned long lastStepTime = 0;
const unsigned long stepInterval = 2000; // Speed control (lower value = faster rotation)

// Blynk Virtual Pin 0: Light Control
BLYNK_WRITE(V0) {
  int lightSwitch = param.asInt();
  digitalWrite(LIGHT_PIN, lightSwitch);
  Serial.print("Light Status: ");
  Serial.println(lightSwitch ? "ON" : "OFF");
}

// Blynk Virtual Pin 1: Fan Control
BLYNK_WRITE(V1) {
  fanState = param.asInt();
  Serial.print("Fan Status: ");
  Serial.println(fanState ? "RUNNING" : "STOPPED");
}

void setup() {
  Serial.begin(115200);
  
  // Configure hardware pins
  pinMode(LIGHT_PIN, OUTPUT);
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  
  // Establish default fan rotation direction
  digitalWrite(DIR_PIN, HIGH); 
  
  // Establish connection to Blynk Cloud
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  Blynk.run(); // Essential routine to maintain IoT cloud sync
  
  // Execute stepper motor rotation if fan is activated via dashboard
  if (fanState == 1) {
    if (micros() - lastStepTime >= stepInterval) {
      lastStepTime = micros();
      digitalWrite(STEP_PIN, !digitalRead(STEP_PIN)); // Toggle step pin to move motor
    }
  }
}