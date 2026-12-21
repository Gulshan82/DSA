#pragma GCC optimize("O3,unroll-loops")
#include <string>
#include <cstring>
#include <cctype>

class Solution {
    int n1, n2;
    std::string a, b;
    bool vis[41][41][2001];

    bool dfs(int i, int j, int diff) {
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        if (vis[i][j][diff + 1000]) {
            return false;
        }
        vis[i][j][diff + 1000] = true;

        if (diff == 0 && i < n1 && j < n2 && !std::isdigit(a[i]) && !std::isdigit(b[j])) {
            if (a[i] == b[j] && dfs(i + 1, j + 1, 0)) {
                return true;
            }
        }

        if (diff <= 0 && i < n1) {
            if (std::isdigit(a[i])) {
                int val = 0;
                for (int k = i; k < n1 && std::isdigit(a[k]); ++k) {
                    val = val * 10 + (a[k] - '0');
                    if (dfs(k + 1, j, diff + val)) {
                        return true;
                    }
                }
            } else if (diff < 0) {
                if (dfs(i + 1, j, diff + 1)) {
                    return true;
                }
            }
        }

        if (diff >= 0 && j < n2) {
            if (std::isdigit(b[j])) {
                int val = 0;
                for (int k = j; k < n2 && std::isdigit(b[k]); ++k) {
                    val = val * 10 + (b[k] - '0');
                    if (dfs(i, k + 1, diff - val)) {
                        return true;
                    }
                }
            } else if (diff > 0) {
                if (dfs(i, j + 1, diff - 1)) {
                    return true;
                }
            }
        }

        return false;
    }

public:
    bool possiblyEquals(std::string s1, std::string s2) {
        a = std::move(s1);
        b = std::move(s2);
        n1 = a.size();
        n2 = b.size();
        std::memset(vis, 0, sizeof(vis));
        return dfs(0, 0, 0);
    }
};
