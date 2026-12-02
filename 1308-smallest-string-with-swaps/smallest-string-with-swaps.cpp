#pragma GCC optimize("O3,unroll-loops")
#include <string>
#include <vector>
#include <numeric>
#include <algorithm>

class Solution {
    std::vector<int> parent, sz;

    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }

    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a != b) {
            if (sz[a] < sz[b]) std::swap(a, b);
            parent[b] = a;
            sz[a] += sz[b];
        }
    }

public:
    std::string smallestStringWithSwaps(std::string s, std::vector<std::vector<int>>& pairs) {
        int n = s.size();
        parent.resize(n);
        sz.assign(n, 1);
        std::iota(parent.begin(), parent.end(), 0);

        for (const auto& p : pairs) {
            unite(p[0], p[1]);
        }

        std::vector<std::vector<int>> comp_idx(n);
        std::vector<std::string> comp_chars(n);
        for (int i = 0; i < n; ++i) {
            int r = find(i);
            comp_idx[r].push_back(i);
            comp_chars[r].push_back(s[i]);
        }

        for (int i = 0; i < n; ++i) {
            if (comp_idx[i].size() > 1) {
                std::sort(comp_chars[i].begin(), comp_chars[i].end());
                for (size_t k = 0; k < comp_idx[i].size(); ++k) {
                    s[comp_idx[i][k]] = comp_chars[i][k];
                }
            }
        }

        return s;
    }
};