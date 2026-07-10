import heapq
import uuid
import threading


class FleetManager:

    def __init__(self, map_data):

        self.nodes = map_data["nodes"]

        self.waiting_missions = []
        self.running_missions = {}
        self.finished_missions = {}

        # Protege les 3 listes contre les acces concurrents
        # (thread d'attribution automatique + routes Flask)
        self._lock = threading.Lock()

    # -------------------------------------------------
    # Dijkstra
    # -------------------------------------------------

    def shortest_path(self, start, end):

        distances = {node: float("inf") for node in self.nodes}
        previous = {}

        distances[start] = 0

        queue = [(0, start)]

        while queue:

            current_distance, current = heapq.heappop(queue)

            if current_distance > distances[current]:
                continue

            if current == end:
                break

            for neighbor in self.nodes[current]["neighbors"]:

                next_node = neighbor["node"]
                weight = neighbor["distance"]

                new_distance = current_distance + weight

                if new_distance < distances[next_node]:

                    distances[next_node] = new_distance
                    previous[next_node] = current

                    heapq.heappush(queue, (new_distance, next_node))

        if distances[end] == float("inf"):
            return None

        path = []

        node = end

        while node != start:
            path.append(node)
            node = previous[node]

        path.append(start)
        path.reverse()

        return path

    # -------------------------------------------------
    # Chemin -> actions
    # -------------------------------------------------

    def path_to_actions(self, path):

        actions = []

        for i in range(len(path) - 1):

            current = path[i]
            nxt = path[i + 1]

            for neighbor in self.nodes[current]["neighbors"]:

                if neighbor["node"] == nxt:
                    actions.append(neighbor["action"])
                    break

        actions.append("STOP")

        return actions

    # -------------------------------------------------
    # Distance d'un chemin
    # -------------------------------------------------

    def compute_distance(self, path):

        distance = 0

        for i in range(len(path) - 1):

            current = path[i]
            nxt = path[i + 1]

            for neighbor in self.nodes[current]["neighbors"]:

                if neighbor["node"] == nxt:
                    distance += neighbor["distance"]
                    break

        return distance

    # -------------------------------------------------
    # Choix de la meilleure voiture
    # -------------------------------------------------

    def choose_car(self, cars_status, destination):

        best_device = None
        best_path = None
        best_distance = float("inf")

        for device, info in cars_status.items():

            if info["busy"]:
                continue

            start = info["position"]

            path = self.shortest_path(start, destination)

            if path is None:
                continue

            distance = self.compute_distance(path)

            if distance < best_distance:

                best_distance = distance
                best_device = device
                best_path = path

        if best_device is None:
            return None

        return {
            "device": best_device,
            "distance": best_distance,
            "path": best_path,
            "actions": self.path_to_actions(best_path)
        }

    # -------------------------------------------------
    # Creation d'une mission
    # -------------------------------------------------

    def create_mission(self, destination):

        mission = {
            "mission_id": str(uuid.uuid4()),
            "device": None,
            "destination": destination,
            "distance": 0,
            "path": [],
            "actions": [],
            "status": "WAITING"
        }

        with self._lock:
            self.waiting_missions.append(mission)

        return mission

    # -------------------------------------------------
    # Attribution automatique
    # -------------------------------------------------

    def assign_waiting_missions(self, cars_status):

        assigned = []
        remaining = []

        with self._lock:

            for mission in self.waiting_missions:

                car = self.choose_car(
                    cars_status,
                    mission["destination"]
                )

                if car is None:
                    remaining.append(mission)
                    continue

                mission["device"] = car["device"]
                mission["distance"] = car["distance"]
                mission["path"] = car["path"]
                mission["actions"] = car["actions"]
                mission["status"] = "RUNNING"

                # On marque la voiture occupee
                cars_status[car["device"]]["busy"] = True

                self.running_missions[mission["mission_id"]] = mission

                assigned.append(mission)

            self.waiting_missions = remaining

        return assigned

    # -------------------------------------------------
    # Fin d'une mission
    # -------------------------------------------------

    def finish_mission(self, mission_id):

        with self._lock:

            if mission_id not in self.running_missions:
                return None

            mission = self.running_missions.pop(mission_id)
            mission["status"] = "FINISHED"
            self.finished_missions[mission_id] = mission

        return mission

    # -------------------------------------------------
    # Getters
    # -------------------------------------------------

    def get_waiting_missions(self):
        with self._lock:
            return list(self.waiting_missions)

    def get_running_missions(self):
        with self._lock:
            return dict(self.running_missions)

    def get_finished_missions(self):
        with self._lock:
            return dict(self.finished_missions)