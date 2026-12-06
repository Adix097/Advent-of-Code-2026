#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using Point = std::pair<int, int>;

std::vector<int> distancesFrom(
    int start,
    const std::vector<std::vector<int>>& adjacency
) {
    std::vector<int> distance(adjacency.size(), -1);
    std::queue<int> queue;
    distance[start] = 0;
    queue.push(start);

    while (!queue.empty()) {
        int current = queue.front();
        queue.pop();

        for (int neighbor : adjacency[current]) {
            if (distance[neighbor] != -1) continue;

            distance[neighbor] = distance[current] + 1;
            queue.push(neighbor);
        }
    }

    return distance;
}

Point orient(Point point, int side_length, int swap_axes, int flip_x, int flip_y) {
    int x = swap_axes ? point.second : point.first;
    int y = swap_axes ? point.first : point.second;

    if (flip_x) x = side_length - 1 - x;
    if (flip_y) y = side_length - 1 - y;

    return {x, y};
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file\n";
        return 1;
    }

    std::vector<std::pair<int, int>> edges;
    std::vector<int> node_ids;
    std::string line;

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        size_t dash = line.find('-');
        if (dash == std::string::npos) {
            std::cerr << "Error: Invalid input line: " << line << '\n';
            return 1;
        }

        int source = std::stoi(line.substr(0, dash));
        node_ids.push_back(source);

        size_t position = dash + 1;
        while (position < line.size()) {
            size_t comma = line.find(',', position);
            int neighbor = std::stoi(line.substr(position, comma - position));

            edges.emplace_back(source, neighbor);
            node_ids.push_back(neighbor);

            if (comma == std::string::npos) break;
            position = comma + 1;
        }
    }

    std::sort(node_ids.begin(), node_ids.end());
    node_ids.erase(
        std::unique(node_ids.begin(), node_ids.end()),
        node_ids.end()
    );

    std::unordered_map<int, int> index_by_id;
    for (int i = 0; i < static_cast<int>(node_ids.size()); ++i) {
        index_by_id[node_ids[i]] = i;
    }

    std::vector<std::vector<int>> adjacency(node_ids.size());
    for (const auto& edge : edges) {
        int source_index = index_by_id.at(edge.first);
        int neighbor_index = index_by_id.at(edge.second);
        adjacency[source_index].push_back(neighbor_index);
        adjacency[neighbor_index].push_back(source_index);
    }

    for (auto& neighbors : adjacency) {
        std::sort(neighbors.begin(), neighbors.end());
        neighbors.erase(
            std::unique(neighbors.begin(), neighbors.end()),
            neighbors.end()
        );
    }

    std::vector<int> corners;
    for (int i = 0; i < static_cast<int>(adjacency.size()); ++i) {
        if (adjacency[i].size() == 2) {
            corners.push_back(i);
        }
    }

    if (corners.size() != 4) {
        std::cerr << "Error: Expected a square grid with four corners\n";
        return 1;
    }

    int corner_a = corners[0];
    std::vector<int> distance_a = distancesFrom(corner_a, adjacency);
    int corner_b = -1;
    int shortest_corner_distance = std::numeric_limits<int>::max();

    for (int corner : corners) {
        if (corner == corner_a) continue;
        if (distance_a[corner] < shortest_corner_distance) {
            shortest_corner_distance = distance_a[corner];
            corner_b = corner;
        }
    }

    int side_length = shortest_corner_distance + 1;
    if (corner_b == -1 ||
        node_ids.size() != static_cast<size_t>(side_length * side_length)
    ) {
        std::cerr << "Error: The lights do not form a square grid\n";
        return 1;
    }

    std::vector<int> distance_b = distancesFrom(corner_b, adjacency);
    std::vector<Point> local_coordinates(node_ids.size());

    for (int i = 0; i < static_cast<int>(node_ids.size()); ++i) {
        if (distance_a[i] == -1 || distance_b[i] == -1) {
            std::cerr << "Error: The graph is disconnected\n";
            return 1;
        }

        int x_numerator = distance_a[i] - distance_b[i] + side_length - 1;
        int y_numerator = distance_a[i] + distance_b[i] - side_length + 1;
        if (x_numerator % 2 != 0 || y_numerator % 2 != 0) {
            std::cerr << "Error: Could not map the graph onto a square grid\n";
            return 1;
        }

        int x = x_numerator / 2;
        int y = y_numerator / 2;
        if (x < 0 || y < 0 || x >= side_length || y >= side_length) {
            std::cerr << "Error: Could not map the graph onto a square grid\n";
            return 1;
        }

        local_coordinates[i] = {x, y};
    }

    const std::vector<std::pair<int, Point>> anchors = {
        {1, {47, 30}},
        {2, {29, 59}},
        {3, {56, 35}}
    };

    for (const auto& anchor : anchors) {
        if (index_by_id.find(anchor.first) == index_by_id.end()) {
            std::cerr << "Error: Anchor light " << anchor.first << " is missing\n";
            return 1;
        }
    }
    if (index_by_id.find(2026) == index_by_id.end()) {
        std::cerr << "Error: Light 2026 is missing\n";
        return 1;
    }

    bool found_orientation = false;
    Point answer;

    for (int swap_axes = 0; swap_axes <= 1; ++swap_axes) {
        for (int flip_x = 0; flip_x <= 1; ++flip_x) {
            for (int flip_y = 0; flip_y <= 1; ++flip_y) {
                Point first_anchor = orient(
                    local_coordinates[index_by_id.at(1)],
                    side_length,
                    swap_axes,
                    flip_x,
                    flip_y
                );
                int offset_x = anchors[0].second.first - first_anchor.first;
                int offset_y = anchors[0].second.second - first_anchor.second;

                bool matches = true;
                for (const auto& anchor : anchors) {
                    int id = anchor.first;
                    const Point& coordinate = anchor.second;
                    Point position = orient(
                        local_coordinates[index_by_id.at(id)],
                        side_length,
                        swap_axes,
                        flip_x,
                        flip_y
                    );
                    if (position.first + offset_x != coordinate.first ||
                        position.second + offset_y != coordinate.second) {
                        matches = false;
                        break;
                    }
                }

                if (matches) {
                    Point target = orient(
                        local_coordinates[index_by_id.at(2026)],
                        side_length,
                        swap_axes,
                        flip_x,
                        flip_y
                    );
                    answer = {target.first + offset_x, target.second + offset_y};
                    found_orientation = true;
                }
            }
        }
    }

    if (!found_orientation) {
        std::cerr << "Error: The anchor coordinates do not match the grid\n";
        return 1;
    }

    std::cout << "Coordinates of light: " << answer.first << ',' << answer.second << '\n';
    return 0;
}
