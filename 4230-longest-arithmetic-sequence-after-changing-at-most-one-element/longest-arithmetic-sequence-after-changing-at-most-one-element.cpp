#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <algorithm>

class Solution {
public:
    int longestArithmetic(std::vector<int>& nums) {
        int n = nums.size();
        if (n <= 3) return n;

        std::vector<int> left(n, 2), right(n, 2);
        left[0] = 1;
        right[n - 1] = 1;

        for (int i = 2; i < n; ++i) {
            if ((long long)nums[i] - nums[i - 1] == (long long)nums[i - 1] - nums[i - 2]) {
                left[i] = left[i - 1] + 1;
            }
        }

        for (int i = n - 3; i >= 0; --i) {
            if ((long long)nums[i + 1] - nums[i] == (long long)nums[i + 2] - nums[i + 1]) {
                right[i] = right[i + 1] + 1;
            }
        }

        int ans = 3;
        for (int i = 0; i < n; ++i) {
            ans = std::max(ans, left[i]);
            if (i + 1 < n) ans = std::max(ans, left[i] + 1);
            if (i > 0) ans = std::max(ans, right[i] + 1);
        }

        for (int i = 1; i < n - 1; ++i) {
            long long diff2 = (long long)nums[i + 1] - nums[i - 1];
            if ((diff2 & 1LL) == 0) {
                long long d = diff2 / 2;
                int L = (i >= 2 && (long long)nums[i - 1] - nums[i - 2] == d) ? left[i - 1] : 1;
                int R = (i + 2 < n && (long long)nums[i + 2] - nums[i + 1] == d) ? right[i + 1] : 1;
                ans = std::max(ans, L + 1 + R);
            }
        }

        return ans;
    }
};
