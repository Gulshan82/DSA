class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
        unordered_map<int, vector<int>> adj;
        unordered_map<int, int> in, out;

        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            out[p[0]]++;
            in[p[1]]++;
        }

        int start = pairs[0][0];

        for (auto& [node, degree] : out) {
            if (degree - in[node] == 1) {
                start = node;
                break;
            }
        }

        vector<int> path;
        stack<int> st;
        st.push(start);

        while (!st.empty()) {
            int node = st.top();

            if (!adj[node].empty()) {
                int next = adj[node].back();
                adj[node].pop_back();
                st.push(next);
            } else {
                path.push_back(node);
                st.pop();
            }
        }

        reverse(path.begin(), path.end());

        vector<vector<int>> ans;
        for (int i = 1; i < path.size(); i++) {
            ans.push_back({path[i - 1], path[i]});
        }

        return ans;
    }
};