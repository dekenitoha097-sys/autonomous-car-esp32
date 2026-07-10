# HERA - Hestim Experimental Robotic Assistant

Système de flotte de 2 robots autonomes sur ESP32, avec serveur de dispatch et interface web.

## Architecture

```
ESP32 (HERA_X1) <──┐
                    ├──> MQTT (Mosquitto) <──> Serveur Flask <──> Web Dashboard
ESP32 (HERA_X2) <──┘                                     (localhost:5000)
```

## Matériel

- **Carte** : ESP32-DevKit
- **Motors** : 2 DC via L298N
- **Capteurs** : 2x IR suiveur de ligne (gauche/droite)
- **Localisation** : RFID RC522, 6 cartes MIFARE Classic
- **Carte labo** : grille 3x2 (A1→C2), 120mm/pas

## Brochage ESP32

| Composant | Pin ESP32 | Rôle |
|-----------|-----------|------|
|ENA        | GPIO 32   | PWM moteur A |
|IN1        | GPIO 27   | Direction A |
|IN2        | GPIO 26   | Direction A |
|ENB        | GPIO 33   | PWM moteur B |
|IN3        | GPIO 25   | Direction B |
|IN4        | GPIO 14   | Direction B |
|IR gauche  | GPIO 21   | Capteur suiveur |
|IR droite  | GPIO 22   | Capteur suiveur |
|RFID SDA   | GPIO 5    | RC522 |
|RFID RST   | GPIO 4    | RC522 |

## Communication

- **WiFi** : Provisioning via WiFiManager (AP "ESP32-Setup")
- **MQTT** : Broker local `10.42.0.1:1883`
  - Souscription : `hestim/esp32/commande`
  - Publication   : `hestim/esp32/status`
- **Protocole** : JSON via ArduinoJson

## Serveur (Python/Flask)

| Fichier | Rôle |
|---------|------|
| `server/main.py` | App Flask, routes API |
| `server/fleet_manager.py` | Dijkstra, attribution missions, calcul chemins/actions |
| `server/utils.py` | Helpers |
| `server/templates/index.html` | Dashboard (polling 4s) |
| `server/maps/labo.json` | Graphe du labo |

## API REST

| Route | Méthode | Description |
|-------|---------|-------------|
| `/api/status` | GET | État de la flotte (position, busy, distance) |
| `/api/nodes` | GET | Liste des nœuds disponibles |
| `/api/create_mission` | POST | Créer une mission `{destination}` |
| `/api/get_waiting_missions` | GET | Missions en attente + en cours |

## Démarrage rapide

```bash
# Installer les dépendances serveur
cd server
pip install -r requirements.txt  # flask, flask-cors, etc.

# Lancer le serveur
python server/main.py

# Compiler / Upload ESP32 (PlatformIO)
pio run --target upload
pio device monitor
```

## Flux d'une mission

1. Web Dashboard envoie une destination à `/api/create_mission`
2. Fleet Manager calcule le chemin le plus court (Dijkstra) et les actions (LEFT/RIGHT/STRAIGHT/STOP)
3. MQTT publie la mission JSON sur `hestim/esp32/commande`
4. L'ESP32 exécute les actions via les moteurs et suit la ligne avec les IR
5. Localisation continue par RFID, retour de position via `hestim/esp32/status`

## Carte RFID (labo)

| Nœud | UID |
|------|-----|
| A1 | 4A 20 00 03 |
| A2 | 40 E9 06 85 |
| B1 | 73 99 51 0E |
| B2 | 23 92 0E 0E |
| C1 | 03 A2 9B AA |
| C2 | 63 3B 92 AA |

## Bibliothèques ESP32

```ini
miguelbalboa/MFRC522          # Lecteur RFID
tzapu/WiFiManager             # Provisioning WiFi
knolleary/PubSubClient        # Client MQTT
bblanchon/ArduinoJson         # Parsing JSON
```

## Contribuer

- Brancher le matériel selon le brochage ci-dessus
- Configurer dans `include/config.h` : `MQTT_SERVER`, `MQTT_PORT`, topics, vitesse moteur
- Ajouter des nœuds dans `src/config.cpp` et `maps/labo.json`
