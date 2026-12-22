#pragma GCC optimize("O3,unroll-loops")
#include <string>
#include <algorithm>

class Solution {
public:
    int minDeletion(std::string s, int k) {
        if (k >= 26) return 0;

        int freq[26] = {0};
        for (char c : s) {
            freq[c - 'a']++;
        }

        std::sort(freq, freq + 26);

        int deletions = 0;
        for (int i = 0; i < 26 - k; ++i) {
            deletions += freq[i];
        }

        return deletions;
    }
};
