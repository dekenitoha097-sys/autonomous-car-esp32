#ifndef RFID_READER_H
#define RFID_READER_H

#include <Arduino.h>
#include "config.h"

bool rfid_init();

bool rfid_available();

String rfid_read_id();
String node_from_rfid(const String& uid);

#endif