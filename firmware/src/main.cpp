#include <Adafruit_Sensor.h>
#include <DHT_U.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h> 

#define DHTPIN 13
#define LED 16
#define SERVO_PIN 18
#define DHTTYPE DHT22

// Inicijalizacije
DHT_Unified dht(DHTPIN, DHTTYPE);

// Servo torMo
Servo servo;

// Wifi
const char* ssid = "Wokwi-GUEST";
const char* pwd = "";

// MQTT
const char* mqttServer = "broker.hivemq.com";
const char* topic = "tempdata";
const char* clientID = "ESP32-wokwi"; 

unsigned long previousMillis = 0;
const long interval = 2000; 

String msgStr = "";
float temp, hum;


WiFiClient espClient;
PubSubClient client(espClient);


void setup_wifi() {
  delay(10);
  Serial.print("Connecting to ");
  Serial.println(ssid);
  WiFi.begin(ssid, pwd);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void reconnect() {
  while (!client.connected()) {
    if (client.connect(clientID)) {
      Serial.println("MQTT connected");
      client.subscribe("lights");
      client.subscribe("servo"); 
    }
    else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);  
    }
  }
}

void callback(char* topic, byte* payload, unsigned int length) {
  String data = "";
  for (int i = 0; i < length; i++) {
    data += (char)payload[i];
  }

  if (String(topic) == "lights") {
    if (data == "ON") {
      digitalWrite(LED, HIGH);
    }
    else {
      digitalWrite(LED, LOW);
    }
  }
  else if (String(topic) == "servo") {
    int degree = data.toInt(); 
    servo.write(degree); 
  }
}

void setup() {
  Serial.begin(115200);
  

  dht.begin();

  pinMode(LED, OUTPUT);
  digitalWrite(LED, LOW);



  servo.attach(SERVO_PIN, 500, 2400);
  servo.write(0);


  setup_wifi();
  client.setServer(mqttServer, 1883); 
  client.setCallback(callback); 
}

void loop() {
  if (!client.connected()) { 
    reconnect(); 
  }
  client.loop();
  
  unsigned long currentMillis = millis(); 
  if (currentMillis - previousMillis >= interval) { 
    previousMillis = currentMillis;

    sensors_event_t event;
    
    // Read temperature
    dht.temperature().getEvent(&event);
    if (isnan(event.temperature)) {
      Serial.println(F("Error reading temperature!"));
      temp = 0;
    }
    else {
      temp = event.temperature;
      Serial.print(F("Temp: "));
      Serial.print(temp);
      Serial.println(F("°C"));
    }

    // Read humidity
    dht.humidity().getEvent(&event);
    if (isnan(event.relative_humidity)) {
      Serial.println(F("Error reading humidity!"));
      hum = 0;
    }
    else {
      hum = event.relative_humidity;
      Serial.print(F("Hum: "));
      Serial.print(hum);
      Serial.println(F("%"));
    }


    msgStr = String(temp) + "," + String(hum);
    client.publish(topic, msgStr.c_str());
    msgStr = "";
  }
}