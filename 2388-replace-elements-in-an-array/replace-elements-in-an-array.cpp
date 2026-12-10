class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        unordered_map<int, int> pos;

        for (int i = 0; i < nums.size(); i++) {
            pos[nums[i]] = i;
        }

        for (auto& op : operations) {
            int x = op[0];
            int y = op[1];

            int idx = pos[x];

            nums[idx] = y;

            pos.erase(x);
            pos[y] = idx;
        }

        return nums;
    }
};