/* Sample input:
* rgbrgbrgbr
* ?rv
* o??v???y
* ??bg?v??
* ??b?????
* ???
*/

#include <iostream>
#include <fstream>

int min_instructions(std::string& barcode) {
    for (long unsigned int i = 1; i <= barcode.size(); ++i) {
        std::string pattern(i, '?');
        bool valid = true;

        for (long unsigned int j = 0; j < barcode.size(); ++j) {
            if (barcode[j] == '?') continue;

            if (pattern[j % i] == '?') {
                pattern[j % i] = barcode[j];
            } else if (pattern[j % i] != barcode[j]) {
                valid = false; 
                break;
            }
        }

        if (valid) return i;
    }

    return barcode.size();
}

int main() {
    int total = 0;

    std::ifstream file("input.txt");

    if (!file.is_open()) {
        std::cerr << "Error: Could not open file" << std::endl;
        exit(1);
    }

    std::string barcode;
    std::string combined;
    while (std::getline(file, barcode)) {
        total += min_instructions(barcode);
        combined += barcode;
    }

    file.close();

    std::cout << "Total: " << total << std::endl;
    std::cout << "Total (combined): " << min_instructions(combined) << std::endl;

    return 0;
}