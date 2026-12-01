/*
Sample input:
10
20
20
30
30
30
40
40
40
40
*/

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

    long long top = 1, bottom = 1;
    
    for (int i = 0; i < 3; i++) {
        top *= sortedFreq[i].first; // Part 1: Multiply the top three IDs
        bottom *= sortedFreq[sortedFreq.size() - i - 1].first; // Part 2: Multiply the bottom three IDs
    }

    cout << "Top: " << top << endl << "Bottom: " << bottom << endl;

    return 0;
}
