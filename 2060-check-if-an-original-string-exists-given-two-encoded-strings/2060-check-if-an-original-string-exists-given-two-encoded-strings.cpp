class Solution {
    int memo[41][41][2000];

    bool dfs(int i, int j, int diff, const string& s1, const string& s2) {
        int n1 = s1.size(), n2 = s2.size();
        if (i == n1 && j == n2) {
            return diff == 0;
        }
        
        int& res = memo[i][j][diff + 1000];
        if (res != -1) {
            return res;
        }

        // Case 1: s1[i] is a digit -> try all possible splits of consecutive digits
        if (i < n1 && isdigit(s1[i])) {
            int num = 0;
            for (int k = i; k < n1 && isdigit(s1[k]); ++k) {
                num = num * 10 + (s1[k] - '0');
                if (dfs(k + 1, j, diff + num, s1, s2)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 2: s2[j] is a digit -> try all possible splits of consecutive digits
        if (j < n2 && isdigit(s2[j])) {
            int num = 0;
            for (int k = j; k < n2 && isdigit(s2[k]); ++k) {
                num = num * 10 + (s2[k] - '0');
                if (dfs(i, k + 1, diff - num, s1, s2)) {
                    return res = 1;
                }
            }
            return res = 0;
        }

        // Case 3: Both are letters (or one string is exhausted)
        if (diff > 0) {
            // s1 has extra wildcards that can match s2[j]
            if (j < n2 && dfs(i, j + 1, diff - 1, s1, s2)) {
                return res = 1;
            }
        } else if (diff < 0) {
            // s2 has extra wildcards that can match s1[i]
            if (i < n1 && dfs(i + 1, j, diff + 1, s1, s2)) {
                return res = 1;
            }
        } else {
            // diff == 0: characters at s1[i] and s2[j] must match directly
            if (i < n1 && j < n2 && s1[i] == s2[j] && dfs(i + 1, j + 1, 0, s1, s2)) {
                return res = 1;
            }
        }

        return res = 0;
    }

public:
    bool possiblyEquals(string s1, string s2) {
        memset(memo, -1, sizeof(memo));
        return dfs(0, 0, 0, s1, s2);
    }
};
