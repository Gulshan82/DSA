#pragma GCC optimize("O3,unroll-loops")
#include <string>
#include <vector>

class Solution {
public:
    bool isPrefixString(std::string s, std::vector<std::string>& words) {
        size_t i = 0;
        size_t n = s.size();

        for (const auto& w : words) {
            size_t len = w.size();
            if (i + len > n || s.compare(i, len, w) != 0) {
                return false;
            }
            i += len;
            if (i == n) {
                return true;
            }
        }

        return false;
    }
};
