
#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <PubSubClient.h>

extern const char* DEVICE_NAME;

extern const char* MQTT_SERVER;
extern const int MQTT_PORT;

extern const char* TOPIC_SUB;
extern const char* TOPIC_PUB;

extern String position;
extern bool busy;

extern PubSubClient mqtt;

#endif