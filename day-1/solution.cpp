#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>
#include <fstream>

using namespace std;

int main() {
    ifstream file("input.txt");
    if (!file.is_open()) {
        cerr << "Error opening file!" << endl;
        return 1;
    }

    unordered_map<int, int> freq;
    int id;

    while (file >> id) {
        freq[id]++;
    }

    file.close();

    vector<pair<int, int>> sortedFreq;

    for (auto entry : freq) {
        sortedFreq.push_back(entry);
    }

    sort(sortedFreq.begin(), sortedFreq.end(),
        [](auto a, auto b) {
            return a.second > b.second;
        }
    );

    // Part 1: Multiply the top three IDs
    long long answer = 1;

    for (int i = 0; i < 3; i++) {
        answer *= sortedFreq[i].first;
    }

    cout << answer << endl;

    return 0;
}
