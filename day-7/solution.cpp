/* Sample input:
A is at 10606,13707
B is +17,-161 from A
C is -91,+60 from D
E is at 10379,13888
G is +0,-0 from H
SHOVEL is between F and C
F is at 9960,13817
D is between E and B
*/

#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <vector>
#include <sstream>
#include <string>
#include <cmath>
#include <limits>
#include <utility>

typedef std::vector<int> vi;
typedef std::vector<std::string> vs;
typedef std::vector<vs> vvs;
typedef std::pair<int, int> pii;
typedef std::vector<std::vector<long double>> vvld;

// store occupied coordinates only
// several named locations may share one spot
std::map<pii, std::set<std::string>> grid;
std::map<std::string, pii> locations;

vs split(const std::string& str, char delimiter) {
    vs tokens;
    std::stringstream ss(str);
    std::string token;
    
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

vvs format_instructions(const vs& instructions) {
    vvs formatted;

    for (const std::string& line : instructions) {
        formatted.push_back(split(line, ' '));
    }

    return formatted;
}

pii parse_coords(const std::string& s) {
    size_t comma_pos = s.find(',');

    int x = stoi(s.substr(0, comma_pos));
    int y = stoi(s.substr(comma_pos + 1));

    return {x, y};
}

bool reduce_system(vvld& matrix, size_t variable_count, vi& pivot_rows, std::vector<size_t>& source_rows, size_t& inconsistent_row) {
    const long double epsilon = 1e-12L;
    size_t pivot_row = 0;
    pivot_rows.assign(variable_count, -1);

    for (size_t column = 0; column < variable_count && pivot_row < matrix.size(); ++column) {
        size_t best_row = pivot_row;

        // partial pivoting keeps roundoff from sending coordinates into the lava
        for (size_t row = pivot_row + 1; row < matrix.size(); ++row) {
            if (std::fabs(matrix[row][column]) > std::fabs(matrix[best_row][column])) {
                best_row = row;
            }
        }

        if (std::fabs(matrix[best_row][column]) < epsilon) {
            continue;
        }

        std::swap(matrix[pivot_row], matrix[best_row]);
        std::swap(source_rows[pivot_row], source_rows[best_row]);

        long double pivot = matrix[pivot_row][column];
        for (size_t j = 0; j < variable_count + 2; ++j) {
            matrix[pivot_row][j] /= pivot;
        }

        for (size_t row = 0; row < matrix.size(); ++row) {
            if (row == pivot_row) {
                continue;
            }
            long double factor = matrix[row][column];
            if (std::fabs(factor) < epsilon) {
                matrix[row][column] = 0;
                continue;
            }
            for (size_t j = 0; j < variable_count + 2; ++j) {
                matrix[row][j] -= factor * matrix[pivot_row][j];
            }
        }

        pivot_rows[column] = static_cast<int>(pivot_row);
        ++pivot_row;
    }

    for (size_t row = pivot_row; row < matrix.size(); ++row) {
        bool zero_row = true;
        for (size_t column = 0; column < variable_count; ++column) {
            if (std::fabs(matrix[row][column]) >= epsilon) {
                zero_row = false;
                break;
            }
        }
        if (zero_row &&
            (std::fabs(matrix[row][variable_count]) >= epsilon ||
             std::fabs(matrix[row][variable_count + 1]) >= epsilon)) {
            inconsistent_row = source_rows[row];
            return false;
        }
    }
    return true;
}

bool get_integer_coordinate(const vvld& matrix, const vi& pivot_rows, size_t variable_count, size_t variable, size_t coordinate, int& result) {
    const long double epsilon = 1e-9L;
    int row = pivot_rows[variable];
    if (row < 0) {
        return false;
    }

    for (size_t column = 0; column < variable_count; ++column) {
        // pivot that still depends on a free variable isn't a unique location
        if (pivot_rows[column] < 0 &&
            std::fabs(matrix[row][column]) >= epsilon) {
            return false;
        }
    }

    long double value = matrix[row][variable_count + coordinate];
    long double rounded = std::round(value);
    if (std::fabs(value - rounded) >= epsilon ||
        rounded < std::numeric_limits<int>::min() ||
        rounded > std::numeric_limits<int>::max()) {
        return false;
    }

    result = static_cast<int>(rounded);
    return true;
}

int main() {
    std::ifstream input("input.txt");
    if (!input) {
        std::cerr << "Could not open input.txt\n";
        return 1;
    }

    vs instructions;
    std::string line;
    while (std::getline(input, line)) {
        if (!line.empty()) {
            instructions.push_back(line);
        }
    }

    vvs formatted = format_instructions(instructions);
    std::map<std::string, size_t> indices;
    const auto register_name = [&indices](const std::string& name) {
        if (indices.find(name) == indices.end()) {
            size_t index = indices.size();
            indices.insert(std::make_pair(name, index));
        }
    };

    for (size_t i = 0; i < formatted.size(); ++i) {
        const vs& instruction = formatted[i];
        register_name(instruction[0]);

        if (instruction[2] == "between") {
            register_name(instruction[3]);
            register_name(instruction[5]);
        } else if (instruction.size() > 4 && instruction[3] == "from") {
            register_name(instruction[4]);
        } else if (instruction[2] != "at") {
            std::cerr << "Unrecognized instruction: " << instructions[i] << '\n';
            return 1;
        }
    }

    size_t variable_count = indices.size();
    vvld matrix(formatted.size(), std::vector<long double>(variable_count + 2, 0));

    for (size_t row = 0; row < formatted.size(); ++row) {
        const vs& instruction = formatted[row];

        if (instruction[2] == "at") {
            pii coords = parse_coords(instruction[3]);
            matrix[row][indices.at(instruction[0])] += 1;
            matrix[row][variable_count] = coords.first;
            matrix[row][variable_count + 1] = coords.second;
        } else if (instruction[2] == "between") {
            matrix[row][indices.at(instruction[0])] += 2;
            matrix[row][indices.at(instruction[3])] -= 1;
            matrix[row][indices.at(instruction[5])] -= 1;
        } else {
            pii offset = parse_coords(instruction[2]);
            matrix[row][indices.at(instruction[0])] += 1;
            matrix[row][indices.at(instruction[4])] -= 1;
            matrix[row][variable_count] = offset.first;
            matrix[row][variable_count + 1] = offset.second;
        }
    }

    vi pivot_rows;
    std::vector<size_t> source_rows(formatted.size());
    for (size_t i = 0; i < source_rows.size(); ++i) {
        source_rows[i] = i;
    }
    size_t inconsistent_row = 0;
    if (!reduce_system(matrix, variable_count, pivot_rows, source_rows, inconsistent_row)) {
        std::cerr << "Inconsistent location instruction: " << instructions[inconsistent_row] << '\n';
        return 1;
    }

    for (std::map<std::string, size_t>::const_iterator it = indices.begin(); it != indices.end(); ++it) {
        int x, y;

        if (
            get_integer_coordinate(matrix, pivot_rows, variable_count, it->second, 0, x) &&
            get_integer_coordinate(matrix, pivot_rows, variable_count, it->second, 1, y)
        ) {
            pii coords = {x, y};
            locations[it->first] = coords;
            grid[coords].insert(it->first);
        }
    }

    std::map<std::string, pii>::const_iterator shovel_pos = locations.find("SHOVEL");
    std::map<std::string, pii>::const_iterator X_pos = locations.find("X");

    if (shovel_pos == locations.end()) {
        std::cerr << "Could not determine SHOVEL's coordinates\n";
        return 1;
    }
    if (X_pos == locations.end()) {
        std::cerr << "Could not uniquely determine X's integer coordinates\n";
        return 1;
    }

    std::cout << "Shovel is found at " << shovel_pos->second.first << ", " << shovel_pos->second.second << '\n';
    std::cout << "X is found at " << X_pos->second.first << ", " << X_pos->second.second << '\n';
    return 0;
}