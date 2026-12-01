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
        int min0{1000};
        int min0_key{};
        int min1{1000};
        int min1_key{};
        int min2{1000};
        int min2_key{};
        for (const auto& num_freq : frequency) {
            if (num_freq.second < min0) {
                min2 = min1;
                min2_key = min1_key;
                min1 = min0;
                min1_key = min0_key;
                min0 = num_freq.second;
                min0_key = num_freq.first;
            } 
            else if (num_freq.second < min1) {
                min2 = min1;
                min2_key = min1_key;
                min1 = num_freq.second;
                min1_key = num_freq.first;
            }
            else if (num_freq.second < min2) {
                min2 = num_freq.second;
                min2_key = num_freq.first;
            }
        }
        std::cout << min0_key * min1_key * min2_key << " @djngalja\n";
    }
    return 0;
}