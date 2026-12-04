#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::vector<std::string> barcodes;
        for (std::string temp; file >> temp; ) {
            barcodes.push_back(temp);
        }
        int res{};
        for (std::string code : barcodes) {
            int code_sz = code.size();
            int len{1};
            bool not_found{true};
            while (not_found) {
                std::string instr = code.substr(0, len);
                bool is_match{true};
                for (int i = len; i <  code_sz && is_match; i += len) {
                    for (int j = 0; j < len; ++j) {
                        if (i + j >= code_sz) { break; }
                        if (code[i + j] != '?') {
                            if (instr[j] == '?') { instr[j] = code[i + j]; }
                            if (instr[j] != '?' && instr[j] != code[i + j]) {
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
            res += len;
        }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}