#include <WiFi.h>
#include <WiFiManager.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "sendData.h"
#include "connection.h"
#include "config.h"
#include "fleet_mission.h"
#include "rfid_reader.h"

WiFiClient espClient;
PubSubClient mqtt(espClient);

//==================================================
// MQTT Callback
//==================================================

void waitStartPosition()
{
    Serial.println();
    Serial.println("=================================");
    Serial.println("Recherche de la position initiale...");
    Serial.println("Placez le robot sur une carte RFID.");
    Serial.println("=================================");

    while (true)
    {
        if (rfid_available())
        {
            String uid = rfid_read_id();

            Serial.print("UID detecte : ");
            Serial.println(uid);

            // Recherche dans la table des noeuds
            for (int i = 0; i < NODE_COUNT; i++)
            {
                if (uid.equalsIgnoreCase(nodes[i].uid))
                {
                    position = nodes[i].node;

                    Serial.println();
                    Serial.print("Position initiale : ");
                    Serial.println(position);

                    return;
                }
            }

            Serial.println("Carte RFID inconnue.");
        }

        delay(100);
    }
}

void callback(char *topic, byte *payload, unsigned int length)
{
  Serial.println("----------- MQTT -----------");
  Serial.print("Topic : ");
  Serial.println(topic);

  String message;

  for (unsigned int i = 0; i < length; i++)
    message += (char)payload[i];

  Serial.print("Message : ");
  Serial.println(message);

  // Ici tu traiteras tes messages
  Mission mission;
  mission = json_to_mission(message, mission);
  exec_mission(mission);
}

//==================================================
// Setup
//==================================================

void setup()
{
  Serial.begin(115200);

  //------------------------------------------------
  // WiFiManager
  //------------------------------------------------

  WiFiManager wm;

  // wm.resetSettings(); // Décommenter pour effacer le WiFi enregistré

  bool wifiOK = wm.autoConnect("ESP32-Setup");

  if (!wifiOK)
  {
    Serial.println("Connexion impossible");

    delay(3000);
    ESP.restart();
  }
  rfid_init();
  setupMotors();
  waitStartPosition();

  Serial.println();
  Serial.println("WiFi connecté");
  Serial.print("IP : ");
  Serial.println(WiFi.localIP());

  //------------------------------------------------
  // MQTT
  //------------------------------------------------

  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
  mqtt.setCallback(callback);
}

//==================================================
// Loop
//==================================================

void loop()
{
  //------------------------------------------------
  // Vérification WiFi
  //------------------------------------------------

  if (WiFi.status() != WL_CONNECTED)
  {
    Serial.println("WiFi perdu");

    WiFi.reconnect();

    while (WiFi.status() != WL_CONNECTED)
    {
      delay(500);
      Serial.print(".");
    }

    Serial.println();
    Serial.println("WiFi reconnecté");
  }

  //------------------------------------------------
  // Vérification MQTT
  //------------------------------------------------

  if (!mqtt.connected())
    reconnectMQTT();

  mqtt.loop();

  //------------------------------------------------
  // Exemple d'envoi toutes les 5 secondes
  //------------------------------------------------

  /*
  if (rfid_available())
  {
    String id = rfid_read_id();

    Serial.print("RFID detecte : ");
    Serial.println(id);
  }*/

  static unsigned long precedent = 0;

  if (millis() - precedent > 5000)
  {
    precedent = millis();

    envoyerMessage("Bonjour depuis ESP32");
    envoyerStatus();
  }
}