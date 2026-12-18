#pragma GCC optimize("O3,unroll-loops")
#include <vector>

class Solution {
    struct Line {
        long long m, b;
        long long eval(long long x) const {
            return m * x + b;
        }
    };

    bool isBad(const Line& l1, const Line& l2, const Line& l3) {
        return (__int128)(l2.b - l1.b) * (l2.m - l3.m) >= (__int128)(l3.b - l2.b) * (l1.m - l2.m);
    }

public:
    long long minimumCost(std::vector<int>& nums, std::vector<int>& cost, int k) {
        int n = nums.size();
        std::vector<long long> P(n + 1, 0), C(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            P[i + 1] = P[i] + nums[i];
            C[i + 1] = C[i] + cost[i];
        }

        long long total_cost = C[n];
        long long K = k;

        std::vector<Line> hull(n + 1);
        int head = 0, tail = 0;
        hull[tail++] = {0, 0};

        long long dp = 0;
        for (int r = 1; r <= n; ++r) {
            long long x = P[r];
            while (tail - head >= 2 && hull[head + 1].eval(x) <= hull[head].eval(x)) {
                ++head;
            }

            dp = P[r] * C[r] + K * total_cost + hull[head].eval(x);

            Line next_line = {-C[r], dp - K * C[r]};
            while (tail - head >= 2 && isBad(hull[tail - 2], hull[tail - 1], next_line)) {
                --tail;
            }
            hull[tail++] = next_line;
        }

        return dp;
    }
};
