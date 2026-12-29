#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <algorithm>

class Solution {
public:
    int maxProfit(int n, std::vector<std::vector<int>>& edges, std::vector<int>& score) {
        if (edges.empty()) {
            std::vector<int> s = score;
            std::sort(s.begin(), s.end());
            int ans = 0;
            for (int i = 0; i < n; ++i) {
                ans += (i + 1) * s[i];
            }
            return ans;
        }

        std::vector<int> pre(n, 0);
        for (const auto& e : edges) {
            pre[e[1]] |= (1 << e[0]);
        }

        int full = (1 << n) - 1;
        std::vector<int> dp(1 << n, -1);
        dp[0] = 0;

        for (int mask = 0; mask < full; ++mask) {
            int cur = dp[mask];
            if (cur == -1) continue;

            int pos = __builtin_popcount(mask) + 1;
            int rem = full ^ mask;

            while (rem) {
                int v = __builtin_ctz(rem);
                rem &= rem - 1;

                if ((mask & pre[v]) == pre[v]) {
                    int nmask = mask | (1 << v);
                    int cand = cur + pos * score[v];
                    if (cand > dp[nmask]) {
                        dp[nmask] = cand;
                    }
                }
            }
        }

        return dp[full];
    }
};
