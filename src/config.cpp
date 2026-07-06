#include "config.h"
#include <PubSubClient.h>

//==================================================
// Configuration
//==================================================

// HERA : Hestim experimental robotic assistant

const char* DEVICE_NAME = "HERA_X1";

const char* MQTT_SERVER = "192.168.11.115";
const int MQTT_PORT = 1883;

const char* TOPIC_SUB = "hestim/esp32/commande";
const char* TOPIC_PUB = "hestim/esp32/status";

String position = "A1";
bool busy = false;