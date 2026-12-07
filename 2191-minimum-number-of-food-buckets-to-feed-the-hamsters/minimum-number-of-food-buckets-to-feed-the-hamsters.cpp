#pragma GCC optimize("O3,unroll-loops")
#include <string>

class Solution {
public:
    int minimumBuckets(std::string hamsters) {
        int n = hamsters.size();
        int buckets = 0;

        for (int i = 0; i < n; ++i) {
            if (hamsters[i] == 'H') {
                if (i + 1 < n && hamsters[i + 1] == '.') {
                    buckets++;
                    i += 2;
                } else if (i > 0 && hamsters[i - 1] == '.') {
                    buckets++;
                } else {
                    return -1;
                }
            }
        }

        return buckets;
    }
};