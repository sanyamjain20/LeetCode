class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        vector<vector<bool>> can(128, vector<bool>(128, false));

        for (int i = 0; i < 128; i++)
            can[i][i] = true;

        for (auto &v : mappings)
            can[v[0]][v[1]] = true;

        int n = s.size(), m = sub.size();

        for (int i = 0; i + m <= n; i++) {
            bool flag = true;

            for (int j = 0; j < m; j++) {
                if (!can[sub[j]][s[i + j]]) {
                    flag = false;
                    break;
                }
            }

            if (flag) return true;
        }

        return false;
    }
};