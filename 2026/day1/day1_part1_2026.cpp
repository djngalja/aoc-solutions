#include <fstream>
#include <iostream>
#include <string>
#include <map>

int main() {
    std::string f_name{"input.txt"};
    std::ifstream file(f_name);
    if (!file) {
        std::cerr << "File \"" << f_name << "\" not found\n";
    } else {
        std::map<int, int> frequency;
        for (int num; file >> num; ) {
            frequency[num]++;
        }
        int max0{};
        int max0_key{};
        int max1{};
        int max1_key{};
        int max2{};
        int max2_key{};
        for (const auto& num_freq : frequency) {
            if (num_freq.second > max0) {
                max2 = max1;
                max2_key = max1_key;
                max1 = max0;
                max1_key = max0_key;
                max0 = num_freq.second;
                max0_key = num_freq.first;
            } 
            else if (num_freq.second > max1) {
                max2 = max1;
                max2_key = max1_key;
                max1 = num_freq.second;
                max1_key = num_freq.first;
            }
            else if (num_freq.second > max2) {
                max2 = num_freq.second;
                max2_key = num_freq.first;
            }
        }
        std::cout << max0_key * max1_key * max2_key << " @djngalja\n";
    }
    return 0;
}