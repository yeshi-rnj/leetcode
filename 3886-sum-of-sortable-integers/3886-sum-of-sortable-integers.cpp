class Solution {
public:
    int sortableIntegers(vector<int>& nums) {
         int n = nums.size();
        vector<int> P(n, 0);
        for (int i = 1; i < n; i++)
            P[i] = P[i - 1] + (nums[i - 1] > nums[i]);
        int LOG = 1;
        while ((1 << LOG) <= n) LOG++;
        vector<vector<int>> mn(LOG, vector<int>(n)), mx(LOG, vector<int>(n));
        for (int i = 0; i < n; i++) mn[0][i] = mx[0][i] = nums[i];
        for (int j = 1; j < LOG; j++)
            for (int i = 0; i + (1 << j) <= n; i++) {
                mn[j][i] = min(mn[j - 1][i], mn[j - 1][i + (1 << (j - 1))]);
                mx[j][i] = max(mx[j - 1][i], mx[j - 1][i + (1 << (j - 1))]);
            }

        vector<int> lg(n + 2, 0);
        for (int i = 2; i <= n + 1; i++) lg[i] = lg[i / 2] + 1;
        auto qmin = [&](int l, int r) {
            int j = lg[r - l + 1];
            return min(mn[j][l], mn[j][r - (1 << j) + 1]);
        };
        auto qmax = [&](int l, int r) {
            int j = lg[r - l + 1];
            return max(mx[j][l], mx[j][r - (1 << j) + 1]);
        };
        long long ans = 0;
        for (int k = 1; k <= n; k++) {
            if (n % k != 0) continue;
            bool ok = true;
            int prevMax = 0;
            for (int l = 0; l < n; l += k) {
                int r = l + k - 1;
                int cyc = (P[r] - P[l]) + (nums[r] > nums[l] ? 1 : 0);
                if (cyc > 1) { ok = false; break; }

                if (qmin(l, r) < prevMax) { ok = false; break; }
                prevMax = qmax(l, r);
            }

            if (ok) ans += k;
        }
        return ans;
    }
};