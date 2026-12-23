#pragma GCC optimize("O3,unroll-loops")
#include <string>

class Solution {
public:
    long long appealSum(std::string s) {
        int last[26];
        for (int i = 0; i < 26; ++i) {
            last[i] = -1;
        }

        long long ans = 0;
        long long cur = 0;
        int n = s.size();

        for (int i = 0; i < n; ++i) {
            int c = s[i] - 'a';
            cur += i - last[c];
            last[c] = i;
            ans += cur;
        }

        return ans;
    }
};
