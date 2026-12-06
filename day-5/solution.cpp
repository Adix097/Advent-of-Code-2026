#include <iostream>
#include <string>
#include <algorithm>
#include <unordered_set>
#include <fstream>
#include <vector>
#include <queue>

enum class ButtonType {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCTAL,
    BACKSPACE
};

struct Button {
    ButtonType type;
    long long a = 0;
    long long b = 0;
};

// convert button text into a button object
Button parseButton(const std::string& s) {
    if (s == "[oct]") {
        return {ButtonType::OCTAL};
    }

    if (s == "[bksp]") {
        return {ButtonType::BACKSPACE};
    }

    if (s[1] == '*') {
        return {
            ButtonType::MULTIPLY,
            std::stoll(s.substr(2, s.size() - 3))
        };
    }

    if (s[1] == '/') {
        return {
            ButtonType::DIVIDE,
            std::stoll(s.substr(2, s.size() - 3))
        };
    }

    size_t arrow = s.find("->");

    if (arrow != std::string::npos) {
        long long a = std::stoll(s.substr(1, arrow - 1));
        long long b = std::stoll(s.substr(arrow + 2, s.size() - arrow - 3));

        return {ButtonType::REPLACE, a, b};
    }

    return {
        ButtonType::APPEND,
        std::stoll(s.substr(1, s.size() - 2))
    };
}

std::string pressButton(std::string& value, const Button& btn) {
    switch (btn.type) {

        case ButtonType::APPEND: {
            if (value == "0") {
                return std::to_string(btn.a);
            }

            return value + std::to_string(btn.a);
        }

        case ButtonType::MULTIPLY: {
            return std::to_string(std::stoll(value) * btn.a);
        }

        case ButtonType::DIVIDE: {
            return std::to_string(std::stoll(value) / btn.a);
        }

        case ButtonType::REPLACE: {
            std::string a = std::to_string(btn.a);
            std::string b = std::to_string(btn.b);

            for (char& ch : value) {
                if (ch == a[0]) {
                    ch = b[0];
                }
            }

            return value;
        }

        case ButtonType::OCTAL: {
            long long n = std::stoll(value);

            if (n == 0) {
                return "0";
            }

            std::string result;

            while (n > 0) {
                result += char('0' + n % 8);
                n /= 8;
            }

            std::reverse(result.begin(), result.end());

            return result;
        }

        case ButtonType::BACKSPACE: {
            if (value.size() == 1) {
                return "0";
            }

            return value.substr(0, value.size() - 1);
        }
    }

    return ""; // fallback
}

int main() {
    std::ifstream file("input.txt");

    if (!file.is_open()) {
        std::cout << "File not found!\n";
        return 1;
    }

    std::vector<Button> buttons;
    std::string token;

    while (file >> token) {
        buttons.push_back(parseButton(token));
    }

    file.close();

    std::unordered_set<std::string> visited;
    std::queue<std::string> q;

    visited.insert("0");
    q.push("0");

    while (!q.empty()) {
        std::string current = q.front();
        q.pop();

        for (const Button& button : buttons) {
            std::string next = pressButton(current, button);

            if (next.size() > 4) { // Screen cannot display more than four digits
                continue;
            }

            if (visited.insert(next).second) { // Process only numbers we haven't seen before
                q.push(next);
            }
        }
    }

    long long sum = 0;

    for (const std::string& number : visited) {
        sum += std::stoll(number);
    }

    std::cout << "Distinct numbers: " << visited.size() << '\n';
    std::cout << "Sum: " << sum << '\n';

    return 0;
}
