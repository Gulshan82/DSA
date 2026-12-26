#pragma GCC optimize("O3,unroll-loops")
#include <vector>

class Solution {
public:
    std::vector<int> toggleLightBulbs(std::vector<int>& bulbs) {
        bool on[101] = {false};
        for (int b : bulbs) {
            on[b] = !on[b];
        }

        std::vector<int> res;
        for (int i = 1; i <= 100; ++i) {
            if (on[i]) {
                res.push_back(i);
            }
        }

        return res;
    }
};
