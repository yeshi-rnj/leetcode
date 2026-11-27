class Solution {
public:
    int maximumSaleItems(vector<vector<int>>& items, int budget) {
        int n = items.size();
        vector<int> d(n, 0);
        for (int i = 0; i<n; i++) {
            for (int j = 0; j<n; j++) {
                if (i != j && items[j][0] % items[i][0] == 0) d[i]++;
            }
        }
        vector<int> idx(n);
        for (int i = 0; i<n; i++) idx[i] = i;
        sort(idx.begin(), idx.end(), [&](int a, int b) {
            return items[a][1] > items[b][1];
        });
        vector<int> dp(budget+1, -1);
        dp[0] = 0;
        int ans = 0;
        for (int k = 0; k < n; k++) {
            int i = idx[k];
            int p = items[i][1];
            int val = 1 + d[i];
            if (p>budget) continue;
            for (int c = p; c<=budget; c++) {
                if (dp[c-p] >= 0) {
                    ans = max(ans, dp[c-p] + val + (budget-c) / p);
                }
            }
            for (int c = budget; c>=p; c--) {
                if (dp[c - p] >= 0) {
                    dp[c] = max(dp[c], dp[c-p] + val);
                }
            }
        }
        return ans;
    }
};