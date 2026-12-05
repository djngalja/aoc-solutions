#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>

struct Buttons {
    bool oct{};
    bool bksp{};
    std::vector<int> add;
    std::vector<int> mult;
    std::vector<int> div;
    std::unordered_map<int, int> replace;
};

void get_input(const std::string&, Buttons&);
std::unordered_set<int> apply_operations(const std::unordered_set<int>&, const Buttons&);
bool num_too_long(int);


int main() {
    const std::string F_NAME{"input.txt"};
    std::ifstream file(F_NAME);
    if (!file) {
        std::cerr << "File \"" << F_NAME << "\" not found\n";
    } else {
        std::string str;
        std::getline(file, str);
        Buttons buttons;
        get_input(str, buttons);
        std::unordered_set<int> nums{0};
        std::unordered_set<int> nums_copy(nums); 
        size_t old_len = {nums.size()};
        while (true) {
            nums_copy = apply_operations(nums_copy, buttons);
            nums.insert(nums_copy.begin(), nums_copy.end());
            if (nums.size() == old_len) { break; }
            old_len = nums.size();
        }
        int res{};
        for (int num : nums) { res += num; }
        std::cout << res << " @djngalja\n";
    }
    return 0;
}


void get_input(const std::string& str, Buttons& buttons) {
    std::vector<std::string> input;
    std::string temp;
    for (size_t i = 0; i < str.size(); ++i) {
        if (str[i] == '[' || str[i] == ' ') { continue; }
        else if (str[i] == ']') {
            input.push_back(temp);
            temp.clear();
            continue;
        }
        temp += str[i];
    }
    for (const auto& inp : input) {
        if (inp == "oct") { buttons.oct = true; }
        else if (inp == "bksp") { buttons.bksp = true; }
        else if (inp.size() == 1) { buttons.add.push_back(std::stoi(inp)); }
        else if (inp[0] == '*') { buttons.mult.push_back(inp[1] - '0'); }
        else if (inp[0] == '/') { buttons.div.push_back(inp[1] - '0'); }
        else { buttons.replace.insert({inp[0] - '0', inp[3] - '0'}); }
    }
}

std::unordered_set<int> apply_operations(const std::unordered_set<int>& nums, const Buttons& buttons) {
    std::unordered_set<int> results;
    for (int num : nums) {
        for (int add : buttons.add) { 
            int new_num = num * 10 + add;
            if (!num_too_long(new_num)) { results.insert(new_num); }
        }
        for (int mult : buttons.mult) { 
            int new_num = num * mult;
            if (!num_too_long(new_num)) { results.insert(new_num); } 
        }
        for (int div : buttons.div) { results.insert(num / div); }
        if (buttons.bksp) { results.insert(num / 10); }
        if (buttons.oct) {
            std::vector<int> digits;
            int remainder{num};
            while (remainder > 0) {
                digits.push_back(remainder % 8);
                remainder /= 8;
            }
            int res{};
            for (int i = digits.size() - 1; i >= 0; --i) {
                res = res * 10 + digits[i];
            }
            if (!num_too_long(res)) { results.insert(res); }
        }
        for (const auto& replace : buttons.replace) {
            std::string str = std::to_string(num);
            char src = replace.first + '0';
            char res = replace.second + '0';
            for (char& ch : str) {
                if (ch == src) { ch = res; }
            }
            results.insert(std::stoi(str));
        }
    }
    return results;
}

bool num_too_long(int num) {
    if (num == 0) { return false; }
    int len{};
    while (num > 0) {
        ++len;
        num /= 10;
    }
    if (len > 4) { return true; }
    return false;
}