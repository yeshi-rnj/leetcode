class Solution {
public:
    bool isInterleave(string s1, string s2, string s3) {
        int n = s1.size(), m = s2.size();
        if (n + m != (int)s3.size()) return false;
        vector<bool> dp(m + 1, false);
        dp[0] = true;
        for (int i = 0; i <= n; i++) {
            for (int j = 0; j <= m; j++) {
                if (i == 0 && j == 0) continue;
                bool ok = false;
                if (i > 0 && dp[j] && s1[i - 1] == s3[i + j - 1]) ok = true;
                if (j > 0 && dp[j - 1] && s2[j - 1] == s3[i + j - 1]) ok = true;
                dp[j] = ok;
            }
        }
        return dp[m];
    }
};