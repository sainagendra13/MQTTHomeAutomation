#include <SPI.h>
#include <Ethernet.h>
#include <PubSubClient.h>

#define LIGHT1 2
#define LIGHT2 3
#define LIGHT3 4
#define FAN    5
#define LIGHT4 6

byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192, 168, 29, 100);
IPAddress server(192, 168, 29, 100);

EthernetClient ethClient;
PubSubClient mqttClient(ethClient);

void publishfeedback(int pin, const char *device) {
  int var = digitalRead(pin);
  char msgBuffer[50];
  snprintf(msgBuffer, sizeof(msgBuffer), "%s is %s", device, (var == 1) ? "ON" : "OFF");
  mqttClient.publish("home/status", msgBuffer);
}

void subscribeReceive(char* topic, byte* payload, unsigned int length) {
  char buffer[10];
  unsigned int i;
  for(i = 0; i < length && i < 9; i++) {
    buffer[i] = (char)payload[i];
  }
  buffer[i] = '\0';

  int val = 0;
  if(strcmp(buffer, "true") == 0 || strcmp(buffer, "1") == 0) val = 1;
  else if(strcmp(buffer, "false") == 0 || strcmp(buffer, "0") == 0) val = 0;

  if(strcmp(topic, "home/room1/light1") == 0) {
    digitalWrite(LIGHT1, val);
    publishfeedback(LIGHT1, "Top Light in Hall");
  } else if(strcmp(topic, "home/room1/light2") == 0) {
    digitalWrite(LIGHT2, val);
    publishfeedback(LIGHT2, "Lamp in Hall");
  } else if(strcmp(topic, "home/room2/light3") == 0) {
    digitalWrite(LIGHT3, val);
    publishfeedback(LIGHT3, "Top Light in Bed Room");
  } else if(strcmp(topic, "home/room2/fan") == 0) {
    digitalWrite(FAN, val);
    publishfeedback(FAN, "Fan in Bed Room");
  } else if(strcmp(topic, "home/room3/light4") == 0) {
    digitalWrite(LIGHT4, val);
    publishfeedback(LIGHT4, "Lamp in Kitchen");
  }
}

void reconnect() {
  while (!mqttClient.connected()) {
    String clientId = "Uno-";
    clientId += String(random(0xffff), HEX);
    if (mqttClient.connect(clientId.c_str(), "username", "password")) {
      mqttClient.subscribe("home/#");
    } else {
      delay(5000);
    }
  }
}

void setup() {
  pinMode(LIGHT1, OUTPUT);
  pinMode(LIGHT2, OUTPUT);
  pinMode(LIGHT3, OUTPUT);
  pinMode(LIGHT4, OUTPUT);
  pinMode(FAN, OUTPUT);
  
  Ethernet.begin(mac, ip);
  delay(3000);
  
  mqttClient.setServer(server, 1883);
  mqttClient.setCallback(subscribeReceive);
  randomSeed(analogRead(0));
}

void loop() {
  if (!mqttClient.connected()) {
    reconnect();
  }
  mqttClient.loop();
}
