from flask import Flask, request
import paho.mqtt.client as mqtt
import json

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

def on_connect(client, userdata, flags, reason_code, properties=None):
    print("Connecté au broker MQTT")

    client.subscribe(TOPIC_SUB)


def on_message(client, userdata, msg):

    message = msg.payload.decode()

    print("--------------------------------")
    print("Topic :", msg.topic)
    print("Message :", message)

    # Si c'est du JSON
    try:
        data = json.loads(message)
        print(data)
    except:
        pass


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
    return "Serveur Flask + MQTT"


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


if __name__ == "__main__":
    app.run(
        host="0.0.0.0",
        port=5000,
        debug=True
    )