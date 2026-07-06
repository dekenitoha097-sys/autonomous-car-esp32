import heapq


class FleetManager:

    def __init__(self, map_data):
        self.nodes = map_data["nodes"]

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

            if current == end:
                break

            if current_distance > distances[current]:
                continue

            for neighbor in self.nodes[current]["neighbors"]:

                next_node = neighbor["node"]
                weight = neighbor["distance"]

                new_distance = current_distance + weight

                if new_distance < distances[next_node]:
                    distances[next_node] = new_distance
                    previous[next_node] = current

                    heapq.heappush(
                        queue,
                        (new_distance, next_node)
                    )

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
    # Génération des actions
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
    # Choisir la meilleure voiture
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

            distance = 0

            for i in range(len(path) - 1):

                current = path[i]
                nxt = path[i + 1]

                for neighbor in self.nodes[current]["neighbors"]:

                    if neighbor["node"] == nxt:
                        distance += neighbor["distance"]
                        break

            if distance < best_distance:
                best_distance = distance
                best_device = device
                best_path = path

        if best_device is None:
            return None

        return {
            "device": best_device,
            "destination": destination,
            "path": best_path,
            "actions": self.path_to_actions(best_path)
        }