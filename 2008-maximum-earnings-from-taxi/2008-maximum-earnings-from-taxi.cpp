class Solution {
public:
    long long maxTaxiEarnings(int n, vector<vector<int>>& rides) {
        vector<vector<pair<int, int>>> ends(n + 1);
        for (auto& r : rides) {
            ends[r[1]].push_back({r[0], r[1] - r[0] + r[2]});
        }
        vector<long long> dp(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            dp[i] = dp[i - 1];
            for (auto& [s, profit] : ends[i]) {
                dp[i] = max(dp[i], dp[s] + profit);
            }
        }
        return dp[n];
    }
};