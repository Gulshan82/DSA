#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <algorithm>

class Solution {
public:
    int minLights(std::vector<int>& lights) {
        int n = lights.size();
        std::vector<int> diff(n + 1, 0);

        for (int i = 0; i < n; ++i) {
            if (lights[i] > 0) {
                int l = std::max(0, i - lights[i]);
                int r = std::min(n - 1, i + lights[i]);
                diff[l]++;
                diff[r + 1]--;
            }
        }

        int ans = 0;
        int cur = 0;
        int covered_until = -1;

        for (int i = 0; i < n; ++i) {
            cur += diff[i];
            if (cur == 0 && i > covered_until) {
                ans++;
                covered_until = i + 2;
            }
        }

        return ans;
    }
};
