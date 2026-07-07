#include "config.h"
#include <PubSubClient.h>

//==================================================
// Configuration
//==================================================

// HERA : Hestim experimental robotic assistant

const char* DEVICE_NAME = "HERA_X2";

const char* MQTT_SERVER = "172.16.20.161";
const int MQTT_PORT = 1883;

const char* TOPIC_SUB = "hestim/esp32/commande";
const char* TOPIC_PUB = "hestim/esp32/status";

String position = "A1";
bool busy = false;

const int LEFT_IR = 34;
const int RIGHT_IR = 35;

int motor_speed = 150; // Vitesse maximale