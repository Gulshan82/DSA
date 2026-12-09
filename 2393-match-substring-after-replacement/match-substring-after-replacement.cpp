class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        vector<vector<bool>> can(128, vector<bool>(128, false));

        for (int i = 0; i < 128; i++) {
            can[i][i] = true;
        }

        for (auto& m : mappings) {
            can[m[0]][m[1]] = true;
        }

        int n = s.size();
        int m = sub.size();

        for (int i = 0; i + m <= n; i++) {
            bool match = true;

            for (int j = 0; j < m; j++) {
                if (!can[(unsigned char)sub[j]][(unsigned char)s[i + j]]) {
                    match = false;
                    break;
                }
            }

            if (match) return true;
        }

        return false;
    }
};