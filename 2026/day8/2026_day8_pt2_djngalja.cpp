#include <fstream>
#include <iostream>
#include <string>
#include <sstream>
#include <vector>

char get_char(long, const std::string&);


int main() {
    const long ADJ{100000000000000};
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::string seed;
        long start{};
        long length{};
        for (int i = 0; i < 3; ++i) {
            std::vector<std::string> words;
            std::string temp;
            std::getline(file, temp);
            std::istringstream str(temp);
            for (std::string word; str >> word; ) {
                words.push_back(word);
            }
            if (i == 0) {
                seed = words[1];
            } else if (i == 1) {
                start = std::stol(words[2]);
            } else {
                length = std::stol(words[2]);
            }
        }
        start += (ADJ - 1);
        std::string pswd;
        for (long i = start; i < start + length; ++i) {
            pswd += get_char(i, seed);
        }
        std::cout << pswd << " @djngalja\n";
    }
    return 0;
}


char get_char(long index, const std::string& seed) {
    long seed_sz = seed.size();
    if (index < seed_sz) {
        return seed[index];
    }
    long add{};
    long pswd_sz{seed_sz};
    while (pswd_sz <= index) {
        ++add;
        pswd_sz += add;
    }
    long prev_length = pswd_sz - add; 
    long segment_pos = index - prev_length; 
    long prev_index = 2 * add - segment_pos -  2; 
    return get_char(prev_index, seed);
}