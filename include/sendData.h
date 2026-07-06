#ifndef SEND_DATA_H
#define SEND_DATA_H

#include <Arduino.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

extern PubSubClient mqtt;

void envoyerMessage(const char* message);
void envoyerStatus();


#endif // SEND_DATA_H