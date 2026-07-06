#include "config.h"
#include <PubSubClient.h>

//==================================================
// Configuration
//==================================================

const char* DEVICE_NAME = "ESP32_1";

const char* MQTT_SERVER = "192.168.11.115";
const int MQTT_PORT = 1883;

const char* TOPIC_SUB = "hestim/esp32/commande";
const char* TOPIC_PUB = "hestim/esp32/status";

String position = "A1";
bool busy = false;


