#include <fstream>
#include <iostream>
#include <string>

int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::string barcode;
        for (std::string temp; file >> temp; ) {
            barcode += temp;
        }
        int barcode_sz = barcode.size();
        int len{1};
        bool not_found{true};
        while (not_found) {
            std::string instr = barcode.substr(0, len);
            bool is_match{true};
            for (int i = len; i <  barcode_sz && is_match; i += len) {
                for (int j = 0; j < len; ++j) {
                    if (i + j >= barcode_sz) { break; }
                    if (barcode[i + j] != '?') {
                        if (instr[j] == '?') { instr[j] = barcode[i + j]; }
                        if (instr[j] != '?' && instr[j] != barcode[i + j]) {
                            is_match = false;
                            break;
                        }
                    }  
                }
            }
            if (is_match) {
                not_found = false;
            } else {
                ++len;
            } 
        }
        std::cout << len << " @djngalja\n";
    }
    return 0;
}