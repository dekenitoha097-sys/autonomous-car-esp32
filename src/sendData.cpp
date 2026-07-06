#include "sendData.h"
#include "config.h"

//==================================================
// Envoi MQTT
//==================================================

void envoyerMessage(const char* message)
{
    mqtt.publish(TOPIC_PUB, message);

    Serial.print("Message envoyé : ");
    Serial.println(message);
}

void envoyerStatus()
{
    StaticJsonDocument<256> doc;

    doc["device"] = DEVICE_NAME;
    doc["position"] = position;
    doc["battery"] = 95;
    doc["busy"] = busy;

    char buffer[256];

    serializeJson(doc, buffer);

    mqtt.publish(TOPIC_PUB, buffer);

    Serial.print("JSON envoyé : ");
    Serial.println(buffer);
}
