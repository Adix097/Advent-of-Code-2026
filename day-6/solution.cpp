#include <algorithm>
#include <fstream>
#include <iostream>
#include <queue>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

std::vector<int> findGraphCenter(
    const std::vector<int>& node_ids, 
    const std::vector<std::vector<int>>& adjacency
) {
    const int node_count = static_cast<int>(adjacency.size());
    int radius = node_count;
    std::vector<int> centers;

    for (int start = 0; start < node_count; ++start) {
        std::vector<int> distance(node_count, -1);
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

        int eccentricity = 0;
        for (int value : distance) {
            if (value == -1) return {};
            eccentricity = std::max(eccentricity, value);
        }

        if (eccentricity < radius) {
            radius = eccentricity;
            centers.clear();
        }
        if (eccentricity == radius) {
            centers.push_back(node_ids[start]);
        }
    }

    return centers;
}

int main() {
    std::ifstream file("input.txt");
    if (!file.is_open()) {
        std::cerr << "Error: Could not open input.txt\n";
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
    for (const auto& [source, neighbor] : edges) {
        int source_index = index_by_id.at(source);
        int neighbor_index = index_by_id.at(neighbor);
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

    std::vector<int> centers = findGraphCenter(node_ids, adjacency);
    if (centers.empty()) {
        std::cerr << "Error: The graph is empty or disconnected\n";
        return 1;
    }

    std::cout << "Center light ID(s):";
    for (int center : centers) {
        std::cout << ' ' << center;
    }
    std::cout << '\n';

    return 0;
}
