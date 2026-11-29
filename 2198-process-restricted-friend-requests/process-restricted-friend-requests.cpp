#pragma GCC optimize("O3,unroll-loops")
#include <vector>
#include <bitset>
#include <numeric>

class Solution {
    std::vector<int> parent;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

public:
    std::vector<bool> friendRequests(int n, std::vector<std::vector<int>>& restrictions, std::vector<std::vector<int>>& requests) {
        parent.resize(n);
        std::iota(parent.begin(), parent.end(), 0);

        std::vector<std::bitset<1000>> members(n), enemies(n);
        for (int i = 0; i < n; ++i) {
            members[i].set(i);
        }

        for (const auto& r : restrictions) {
            enemies[r[0]].set(r[1]);
            enemies[r[1]].set(r[0]);
        }

        std::vector<bool> ans;
        ans.reserve(requests.size());

        for (const auto& req : requests) {
            int ru = find(req[0]);
            int rv = find(req[1]);

            if (ru == rv) {
                ans.push_back(true);
            } else if ((members[ru] & enemies[rv]).any()) {
                ans.push_back(false);
            } else {
                parent[rv] = ru;
                members[ru] |= members[rv];
                enemies[ru] |= enemies[rv];
                ans.push_back(true);
            }
        }

        return ans;
    }
};