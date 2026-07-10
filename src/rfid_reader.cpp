#include "rfid_reader.h"

#include <SPI.h>
#include <MFRC522.h>

// -----------------------------
// Configuration des broches
// -----------------------------

// Instance globale du lecteur RFID
static MFRC522 mfrc522(RFID_SDA_PIN, RFID_RST_PIN);

// -----------------------------
// Initialisation
// -----------------------------
bool rfid_init()
{
    SPI.begin();
    mfrc522.PCD_Init();

    delay(50);

    return true;
}

// -----------------------------
// Vérifie si une carte est présente
// -----------------------------
bool rfid_available()
{
    if (!mfrc522.PICC_IsNewCardPresent())
        return false;

    if (!mfrc522.PICC_ReadCardSerial())
        return false;

    return true;
}

// -----------------------------
// Retourne l'UID sous forme de String
// Exemple : "A1B23C4D"
// -----------------------------
String rfid_read_id()
{
    String uid;

    for (byte i = 0; i < mfrc522.uid.size; i++)
    {
        if (mfrc522.uid.uidByte[i] < 0x10)
            uid += "0";

        uid += String(mfrc522.uid.uidByte[i], HEX);
    }

    uid.toUpperCase();

    // Arrêt de la communication avec la carte
    mfrc522.PICC_HaltA();
    mfrc522.PCD_StopCrypto1();

    return uid;
}

String node_from_rfid(const String &uid)
{
    for (int i = 0; i < NODE_COUNT; i++)
    {
        if (nodes[i].uid == uid)
            return nodes[i].node;
    }

    return "";
}