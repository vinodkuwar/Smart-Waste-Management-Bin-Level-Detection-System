
#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

// =================================
// WIFI AND MQTT CONFIGURATION
// =================================

const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

const char* MQTT_SERVER = "broker.hivemq.com";
const int MQTT_PORT = 1883;

const char* MQTT_TOPIC = "smartbin/node1/data";

WiFiClient espClient;
PubSubClient mqtt(espClient);

// =================================
// ESP32 PIN CONFIGURATION
// =================================

#define TRIG_PIN 5
#define ECHO_PIN 18
#define PIR_PIN 27
#define SERVO_PIN 26
#define BUZZER_PIN 14
#define GREEN_LED 25
#define RED_LED 33

// =================================
// SENSOR AND SYSTEM VARIABLES
// =================================

Servo lidServo;

float distance = 0;
float fillLevel = 0;

bool validDistance = false;

unsigned long lastPublish = 0;
unsigned long lastMotion = 0;
unsigned long lastMQTTAttempt = 0;

const unsigned long PUBLISH_INTERVAL = 2000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;

// EASY ULTRASONIC SENSOR RANGE
const float EMPTY_DISTANCE = 30.0;
const float FULL_DISTANCE = 5.0;

// =================================
// WIFI CONNECTION
// =================================

void connectWiFi() {

  Serial.println();
  Serial.println("Connecting to Wokwi WiFi...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD, 6);

  unsigned long startTime = millis();

  while (WiFi.status() != WL_CONNECTED &&
         millis() - startTime < 20000) {

    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println();
    Serial.println("WiFi connected successfully!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

  } else {

    Serial.println();
    Serial.println("WiFi connection failed!");
  }
}

// =================================
// MQTT CONNECTION
// =================================

void connectMQTT() {

  if (WiFi.status() != WL_CONNECTED) return;

  if (mqtt.connected()) return;

  if (millis() - lastMQTTAttempt < MQTT_RETRY_INTERVAL)
    return;

  lastMQTTAttempt = millis();

  Serial.print("Connecting to MQTT...");

  String clientID = "EcoTrack_Node1_";
  clientID += String((uint32_t)ESP.getEfuseMac(), HEX);

  if (mqtt.connect(clientID.c_str())) {

    Serial.println("Connected!");

  } else {

    Serial.print("Connection failed. State: ");
    Serial.println(mqtt.state());
  }
}

// =================================
// ULTRASONIC SENSOR READING
// =================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
      pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  float measuredDistance =
      duration * 0.0343 / 2.0;

  if (measuredDistance < 2 ||
      measuredDistance > 400) {

    return -1;
  }

  return measuredDistance;
}

// =================================
// BIN FILL LEVEL CALCULATION
// =================================

void updateFillLevel() {

  float measured = readDistance();

  if (measured < 0) {

    validDistance = false;

    Serial.println("Ultrasonic reading invalid.");

    return;
  }

  distance = measured;

  validDistance = true;

  fillLevel =
      ((EMPTY_DISTANCE - distance) /
       (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  fillLevel = constrain(fillLevel, 0, 100);
}

// =================================
// AUTOMATIC DUSTBIN LID CONTROL
// =================================

void controlLid() {

  if (digitalRead(PIR_PIN) == HIGH) {

    lastMotion = millis();

    lidServo.write(90);

    Serial.println("Motion detected: Lid OPEN");

  } else if (millis() - lastMotion > 3000) {

    lidServo.write(0);
  }
}

// =================================
// LED AND BUZZER CONTROL
// =================================

void controlIndicators() {

  if (!validDistance) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);

    noTone(BUZZER_PIN);

    return;
  }

  if (fillLevel >= 80) {

    digitalWrite(RED_LED, HIGH);
    digitalWrite(GREEN_LED, LOW);

    tone(BUZZER_PIN, 1000);

  } else {

    digitalWrite(RED_LED, LOW);
    digitalWrite(GREEN_LED, HIGH);

    noTone(BUZZER_PIN);
  }
}

// =================================
// SEND DATA TO DASHBOARD USING MQTT
// =================================

void publishSensorData() {

  if (!mqtt.connected() || !validDistance)
    return;

  char payload[160];

  snprintf(payload, sizeof(payload),
    "{\"level\":%.1f,\"distance\":%.1f,\"motion\":%d}",
    fillLevel,
    distance,
    digitalRead(PIR_PIN));

  bool success = mqtt.publish(MQTT_TOPIC, payload);

  if (success) {

    Serial.print("MQTT Published: ");
    Serial.println(payload);

  } else {

    Serial.println("MQTT publishing failed!");
  }
}

// =================================
// SETUP
// =================================

void setup() {

  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(PIR_PIN, INPUT);

  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);

  lidServo.setPeriodHertz(50);

  lidServo.attach(SERVO_PIN, 500, 2400);

  lidServo.write(0);

  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);

  Serial.println();
  Serial.println("==============================");
  Serial.println(" SMART WASTE MANAGEMENT");
  Serial.println("       ECOTRACK SYSTEM");
  Serial.println("==============================");

  connectWiFi();

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);

  mqtt.setKeepAlive(30);
  mqtt.setSocketTimeout(5);

  Serial.println("ESP32 initialization completed.");
}

// =================================
// MAIN LOOP
// =================================

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  if (!mqtt.connected()) {
    connectMQTT();
  }

  mqtt.loop();

  controlLid();

  updateFillLevel();

  controlIndicators();

  if (millis() - lastPublish >= PUBLISH_INTERVAL) {

    lastPublish = millis();

    Serial.println("------------------------------");

    if (validDistance) {

      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");

      Serial.print("Bin Fill Level: ");
      Serial.print(fillLevel);
      Serial.println("%");

      Serial.print("Motion: ");
      Serial.println(digitalRead(PIR_PIN));

      publishSensorData();

    } else {

      Serial.println("Waiting for valid ultrasonic reading.");
    }
  }

  delay(100);
}
