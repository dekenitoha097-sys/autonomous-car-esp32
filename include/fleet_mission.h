#ifndef FLEET_MISSION_H
#define FLEET_MISSION_H

#include "config.h"

Mission json_to_mission(const String& json, Mission& mission);
void make_mission(String mission_id, String start_position, String end_position);


#endif // FLEET_MISSION_H