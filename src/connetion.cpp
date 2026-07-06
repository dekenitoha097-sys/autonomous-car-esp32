#include "connection.h"
#include "config.h"

//==================================================
// MQTT Reconnexion
//==================================================

void reconnectMQTT()
{
    while (!mqtt.connected())
    {
        Serial.print("Connexion MQTT... ");

        if (mqtt.connect(DEVICE_NAME))
        {
            Serial.println("OK");

            mqtt.subscribe(TOPIC_SUB);

            Serial.println("Abonné au topic :");
            Serial.println(TOPIC_SUB);

        }
        else
        {
            Serial.print("Erreur : ");
            Serial.println(mqtt.state());

            delay(5000);
        }
    }
}