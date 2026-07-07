
#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <vector>


#define ENA 32
#define ENB 14
#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33

extern const char* DEVICE_NAME;

extern const char* MQTT_SERVER;
extern const int MQTT_PORT;

extern const char* TOPIC_SUB;
extern const char* TOPIC_PUB;

extern String position;
extern bool busy;

extern PubSubClient mqtt;

extern const int LEFT_IR;
extern const int RIGHT_IR;
extern int motor_speed;

struct Mission
{
    String mission_id;
    String device;
    String destination;
    int distance;

    std::vector<String> path;
    std::vector<String> actions;

    String status;
};

#endif