#ifndef FLEET_MISSION_H
#define FLEET_MISSION_H

#include "config.h"
#include <ArduinoJson.h>
#include "motor_driver.h"
#include "rfid_reader.h"
#include "sendData.h"
#include "ir_sensor.h"

Mission json_to_mission(const String& json, Mission& mission);
void exec_mission(Mission& mission);


#endif // FLEET_MISSION_H