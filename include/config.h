
#ifndef CONFIG_H
#define CONFIG_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <vector>


/*
#define ENA 32
#define ENB 14
#define IN1 27
#define IN2 26
#define IN3 25
#define IN4 33

// L298N
#define ENA 35
#define IN1 27
#define IN2 26

#define ENB 33
#define IN3 25
#define IN4 14
*/

#define ENA 32
#define IN1 27
#define IN2 26

#define ENB 33
#define IN3 25
#define IN4 14


#define LEFT_IR 21
#define RIGHT_IR 22

extern const char* DEVICE_NAME;

extern const char* MQTT_SERVER;
extern const int MQTT_PORT;

extern const char* TOPIC_SUB;
extern const char* TOPIC_PUB;

extern String position;
extern bool busy;

extern PubSubClient mqtt;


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

struct NodeRFID
{
    String node;
    String uid;
};

extern const NodeRFID nodes[]; 
extern const int NODE_COUNT;

extern bool start_mission;

#define RFID_SDA_PIN  5
#define RFID_RST_PIN  4

#endif