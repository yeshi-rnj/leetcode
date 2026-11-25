class Solution {
public:
    int smallestUniqueSubarray(vector<int>& nums) {
        int n = nums.size();
        vector<int> sa(n), rnk(n), tmp(n);
        for (int i = 0; i < n; i++) {
            sa[i] = i;
            rnk[i] = nums[i];
        }
        for (int k = 1;; k <<= 1) {
            auto cmp = [&](int a, int b) {
                if (rnk[a] != rnk[b]) return rnk[a] < rnk[b];
                int ra = a + k < n ? rnk[a + k] : -1;
                int rb = b + k < n ? rnk[b + k] : -1;
                return ra < rb;
            };
            sort(sa.begin(), sa.end(), cmp);
            tmp[sa[0]] = 0;
            for (int i = 1; i < n; i++)
                tmp[sa[i]] = tmp[sa[i - 1]] + (cmp(sa[i - 1], sa[i]) ? 1 : 0);
            rnk = tmp;
            if (rnk[sa[n - 1]] == n - 1) break;
        }
        vector<int> lcp(max(0, n - 1), 0);
        int h = 0;
        for (int i = 0; i < n; i++) {
            if (rnk[i] == n - 1) { h = 0; continue; }
            int j = sa[rnk[i] + 1];
            while (i + h < n && j + h < n && nums[i + h] == nums[j + h]) h++;
            lcp[rnk[i]] = h;
            if (h > 0) h--;
        }
        int ans = n;
        for (int j = 0; j < n; j++) {
            int l = 0;
            if (j > 0) l = max(l, lcp[j - 1]);
            if (j < n - 1) l = max(l, lcp[j]);
            int len = l + 1;
            if (len <= n - sa[j]) ans = min(ans, len);
        }
        return ans;
    }
};