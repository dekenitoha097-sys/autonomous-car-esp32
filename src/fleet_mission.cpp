#include "fleet_mission.h"

Mission json_to_mission(const String &json, Mission &mission)
{
    JsonDocument doc;

    DeserializationError error = deserializeJson(doc, json);

    if (error)
    {
        Serial.println("Erreur : JSON invalide.");
        return mission;
    }

    // Vérifie que c'est bien une mission
    if (!doc["mission_id"].is<const char *>() ||
        !doc["device"].is<const char *>() ||
        !doc["destination"].is<const char *>() ||
        !doc["distance"].is<int>() ||
        !doc["path"].is<JsonArray>() ||
        !doc["actions"].is<JsonArray>() ||
        !doc["status"].is<const char *>())
    {
        Serial.println("Erreur : le JSON ne correspond pas au format Mission.");
        return mission;
    }

    mission.mission_id = doc["mission_id"].as<String>();
    mission.device = doc["device"].as<String>();
    mission.destination = doc["destination"].as<String>();
    mission.distance = doc["distance"].as<int>();
    mission.status = doc["status"].as<String>();

    mission.path.clear();
    mission.actions.clear();

    for (JsonVariant v : doc["path"].as<JsonArray>())
    {
        mission.path.push_back(v.as<String>());
    }

    for (JsonVariant v : doc["actions"].as<JsonArray>())
    {
        mission.actions.push_back(v.as<String>());
    }

    return mission;
}

void exec_mission(Mission &mission)
{
    busy = true;
    envoyerStatus();

    Serial.println("===== Début mission =====");

    for (int i = 0; i < mission.path.size(); i++)
    {
        String expectedNode = mission.path[i];

        Serial.print("Prochain noeud attendu : ");
        Serial.println(expectedNode);

        while (true)
        {
            // Suivre la ligne en continu
            followLine();

            // Aucun tag détecté
            if (!rfid_available())
                continue;

            // Lecture UID
            String uid = rfid_read_id();

            Serial.print("UID détecté : ");
            Serial.println(uid);

            // Conversion UID -> nom du noeud
            String currentNode = node_from_rfid(uid);

            Serial.print("Noeud détecté : ");
            Serial.println(currentNode);

            // RFID inconnu
            if (currentNode == "")
            {
                Serial.println("RFID inconnu");
                continue;
            }

            // Ce n'est pas le noeud attendu
            if (currentNode != expectedNode)
            {
                Serial.println("Noeud ignoré");
                continue;
            }

            // Mise à jour de la position
            position = currentNode;
            envoyerStatus();

            Serial.print("Position mise à jour : ");
            Serial.println(position);

            // ===========================
            // Destination atteinte
            // ===========================
            if (currentNode == mission.destination)
            {
                Serial.println("===== Mission terminée =====");

                stopMotors();

                busy = false;
                envoyerStatus();

                return;
            }

            // ===========================
            // Action à effectuer
            // ===========================
            String action = mission.actions[i];

            Serial.print("Action : ");
            Serial.println(action);

            if (action == "LEFT")
            {
                turnLeft();
                delay(350);
            }
            else if (action == "RIGHT")
            {
                turnRight();
                delay(350);
            }
            else if (action == "STRAIGHT")
            {
                moveForward();
                delay(150);
            }

            // Aller vers le prochain noeud
            break;
        }
    }

    // Sécurité : si on sort de la boucle
    stopMotors();

    busy = false;
    envoyerStatus();

    Serial.println("Mission terminée (fin de la liste des noeuds)");
}