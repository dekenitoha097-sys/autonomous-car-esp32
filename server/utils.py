import json

def read_map(map_file):
    with open(map_file, "r") as f:
        map_data = json.load(f)
        print(map_data)
    return map_data


def choose_car(cars_status,map, destination = False):
    for device, info in cars_status.items():
        if not info["busy"]:
            return device, info

    return None, None


