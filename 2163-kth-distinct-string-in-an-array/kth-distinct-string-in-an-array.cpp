#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <string>
#include <string_view>
#include <unordered_map>

class Solution {
public:
    std::string kthDistinct(std::vector<std::string>& arr, int k) {
        std::unordered_map<std::string_view, int> freq;
        freq.reserve(arr.size());

        for (const auto& s : arr) {
            freq[s]++;
        }

        for (const auto& s : arr) {
            if (freq[s] == 1 && --k == 0) {
                return s;
            }
        }

        return "";
    }
};
