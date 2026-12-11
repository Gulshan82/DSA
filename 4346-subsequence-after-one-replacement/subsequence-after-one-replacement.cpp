class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int n = s.size(), m = t.size();

        vector<int> pref(n + 1, -2);
        vector<int> suff(n + 1, -1);

        pref[0] = -1;
        int j = 0;

        for (int i = 0; i < n; i++) {
            while (j < m && t[j] != s[i]) {
                j++;
            }

            if (j == m) break;

            pref[i + 1] = j++;
        }

        suff[n] = m;
        j = m - 1;

        for (int i = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) {
                j--;
            }

            if (j < 0) break;

            suff[i] = j--;
        }

        for (int i = 0; i < n; i++) {
            if (pref[i] != -2 && suff[i + 1] != -1 &&
                pref[i] + 1 < suff[i + 1]) {
                return true;
            }
        }

        return false;
    }
};