#include "config.h"
#include <PubSubClient.h>

//==================================================
// Configuration
//==================================================

// HERA : Hestim experimental robotic assistant


const char* DEVICE_NAME = "HERA_X2";

const char* MQTT_SERVER = "10.42.0.1";
const int MQTT_PORT = 1883;

const char* TOPIC_SUB = "hestim/esp32/commande";
const char* TOPIC_PUB = "hestim/esp32/status";

String position = "A1";
bool busy = false;

int motor_speed = 100; // Vitesse maximale

const NodeRFID nodes[] = {
    {"A1", "4A200003"},
    {"A2", "40E90685"},
    {"B1", "7399510E"},{"B2", "23920E0E"},
    {"C1", "03A29BAA"},
    {"C2", "633B92AA"},

};

const int NODE_COUNT = sizeof(nodes) / sizeof(nodes[0]);