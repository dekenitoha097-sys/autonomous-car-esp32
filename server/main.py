from flask import Flask, request, render_template
import paho.mqtt.client as mqtt
import threading
import json
import time

from fleet_manager import FleetManager

# ====================================================
# Chargement de la carte
# ====================================================

with open("maps/labo.json") as f:
    map_data = json.load(f)

fleet = FleetManager(map_data)

app = Flask(__name__)

# ====================================================
# MQTT
# ====================================================

MQTT_BROKER = "localhost"
MQTT_PORT = 1883

TOPIC_STATUS = "hestim/esp32/status"
TOPIC_COMMAND = "hestim/esp32/commande"

# ====================================================
# Etats
# ====================================================

cars_status = {}

# Toutes les missions
missions = {}

# ====================================================
# Attribution automatique
# ====================================================

def assign_waiting_missions():

    while True:

        for mission in missions.values():

            if mission["status"] != "WAITING":
                continue

            assignment = fleet.choose_car(
                cars_status,
                mission["destination"]
            )

            if assignment is None:
                continue

            device = assignment["device"]

            # Mise à jour mission
            mission["device"] = device
            mission["path"] = assignment["path"]
            mission["actions"] = assignment["actions"]
            mission["distance"] = assignment["distance"]
            mission["status"] = "RUNNING"

            # La voiture devient occupée
            cars_status[device]["busy"] = True

            # Envoi MQTT
            client.publish(
                TOPIC_COMMAND,
                json.dumps(mission)
            )

            print("\n========== MISSION ATTRIBUEE ==========")
            print(json.dumps(mission, indent=4))
            print("=======================================\n")

        time.sleep(1)

# ====================================================
# MQTT CALLBACK
# ====================================================

def on_connect(client, userdata, flags, reason_code, properties=None):

    print("Connecté au broker MQTT")

    client.subscribe(TOPIC_STATUS)


def on_message(client, userdata, msg):

    message = msg.payload.decode()

    print("--------------------------------")
    print("Topic :", msg.topic)
    print("Message :", message)

    try:

        data = json.loads(message)

        device = data["device"]

        cars_status[device] = {
            "position": data["position"],
            "battery": data["battery"],
            "busy": data["busy"],
            "last_seen": time.time()
        }

    except Exception as e:
        print(e)

# ====================================================
# MQTT CLIENT
# ====================================================

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)

client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_BROKER, MQTT_PORT)
client.loop_start()

# ====================================================
# Thread attribution automatique
# ====================================================

threading.Thread(
    target=assign_waiting_missions,
    daemon=True
).start()

# ====================================================
# Pages
# ====================================================

@app.route("/")
def index():
    return render_template("index.html")

# ====================================================
# API
# ====================================================

@app.route("/api/status")
def api_status():
    return cars_status


@app.route("/api/nodes")
def api_nodes():
    return list(fleet.nodes.keys())


@app.route("/api/missions")
def api_missions():
    return missions


@app.route("/api/create_mission", methods=["POST"])
def api_create_mission():

    data = request.get_json()

    if not data:
        return {
            "success": False,
            "message": "Aucune donnée."
        }, 400

    destination = data.get("destination")

    if destination not in fleet.nodes:

        return {
            "success": False,
            "message": "Destination inconnue."
        }, 400

    mission = fleet.create_mission(destination)

    missions[mission["mission_id"]] = mission

    print("\n========== NOUVELLE MISSION ==========")
    print(json.dumps(mission, indent=4))
    print("======================================\n")

    return mission

# ====================================================
# Marquer une mission terminée
# ====================================================

@app.route("/api/mission_finished", methods=["POST"])
def mission_finished():

    data = request.get_json()

    mission_id = data["mission_id"]

    if mission_id not in missions:
        return {"success": False}

    mission = missions[mission_id]

    device = mission["device"]

    mission["status"] = "FINISHED"

    if device in cars_status:
        cars_status[device]["busy"] = False

    return {"success": True}

@app.route("/api/get_waiting_missions")
def get_waiting_missions():
    return json.dumps({"missions": fleet.get_waiting_missions()})

@app.route("/api/get_running_missions")
def get_running_missions():
    return json.dumps({"missions": fleet.get_running_missions()})
# ====================================================
# Lancement
# ====================================================

if __name__ == "__main__":

    app.run(
        host="0.0.0.0",
        port=5000,
        debug=True
    )

