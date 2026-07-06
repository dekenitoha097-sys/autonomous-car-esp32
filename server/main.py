from flask import Flask, request, render_template
import paho.mqtt.client as mqtt
import json
import time
from utils import choose_car, read_map
from fleet_manager import FleetManager

with open("maps/labo.json") as f:
    map_data = json.load(f)

fleet = FleetManager(map_data)

app = Flask(__name__)

# =====================================
# Configuration MQTT
# =====================================

MQTT_BROKER = "localhost"
MQTT_PORT = 1883

TOPIC_SUB = "hestim/esp32/status"
TOPIC_PUB = "hestim/esp32/commande"

# =====================================
# Callback MQTT
# =====================================

cars_status = {}

def on_connect(client, userdata, flags, reason_code, properties=None):
    print("Connecté au broker MQTT")

    client.subscribe(TOPIC_SUB)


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

        print(cars_status)

    except Exception as e:
        print(e)

# =====================================
# Client MQTT
# =====================================

client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2)

client.on_connect = on_connect
client.on_message = on_message

client.connect(MQTT_BROKER, MQTT_PORT)

client.loop_start()

# =====================================
# Flask
# =====================================

@app.route("/")
def index():
    mission = fleet.choose_car(
        cars_status,
        "B3"
    )

    print("mission: ", json.dumps(mission, indent=4))
    return render_template("index.html")


@app.route("/envoyer")
def envoyer():

    message = request.args.get("message", "Bonjour ESP32")

    client.publish(TOPIC_PUB, message)

    return "Message envoyé"


@app.route("/envoyer_json")
def envoyer_json():

    data = {
        "device": "ESP32_1",
        "task": "ON"
    }

    client.publish(
        TOPIC_PUB,
        json.dumps(data)
    )

    return "JSON envoyé"

# API 

@app.route("/api/status")
def api_status():
    return json.dumps(cars_status)

@app.route("/api/send_tasks", methods=["POST"])
def api_send_tasks():
    data = request.get_json()

    if not data:
        return json.dumps({"error": "Aucune donnée reçue"}), 400

    client.publish(
        TOPIC_PUB,
        json.dumps(data)
    )

    return json.dumps({"success": True})


if __name__ == "__main__":
    app.run(
        host="0.0.0.0",
        port=5000,
        debug=True
    )