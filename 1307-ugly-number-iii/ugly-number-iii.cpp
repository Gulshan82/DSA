#include <numeric>

class Solution {
public:
    int nthUglyNumber(int n, int a, int b, int c) {
        long long A = a, B = b, C = c;
        long long ab = std::lcm(A, B);
        long long bc = std::lcm(B, C);
        long long ac = std::lcm(A, C);
        long long abc = std::lcm(ab, C);

        long long low = 1, high = 2000000000LL;
        while (low < high) {
            long long mid = low + (high - low) / 2;
            long long cnt = mid / A + mid / B + mid / C
                          - mid / ab - mid / bc - mid / ac
                          + mid / abc;
            if (cnt >= n) {
                high = mid;
            } else {
                low = mid + 1;
            }
        }

        return static_cast<int>(low);
    }
};