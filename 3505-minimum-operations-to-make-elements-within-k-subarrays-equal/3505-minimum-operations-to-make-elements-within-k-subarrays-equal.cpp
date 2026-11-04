class Solution {
    int m, LOG;
    vector<long long> cnt, sm;

    void upd(int i, int dc, long long ds) {
        for (; i <= m; i += i & -i) { cnt[i] += dc; sm[i] += ds; }
    }
    pair<long long, long long> pref(int i) {   
        long long c = 0, s = 0;
        for (; i > 0; i -= i & -i) { c += cnt[i]; s += sm[i]; }
        return {c, s};
    }
    int kth(long long t) {                     
        int pos = 0;
        for (int b = LOG; b >= 0; --b) {
            int np = pos + (1 << b);
            if (np <= m && cnt[np] < t) { pos = np; t -= cnt[np]; }
        }
        return pos + 1;
    }
public:
    long long minOperations(vector<int>& nums, int x, int k) {
        int n = nums.size();
        vector<int> vals(nums.begin(), nums.end());
        sort(vals.begin(), vals.end());
        vals.erase(unique(vals.begin(), vals.end()), vals.end());
        m = vals.size();
        LOG = 0;
        while ((1 << (LOG + 1)) <= m) ++LOG;
        cnt.assign(m + 1, 0);
        sm.assign(m + 1, 0);
        vector<int> id(n);
        for (int i = 0; i < n; ++i)
            id[i] = lower_bound(vals.begin(), vals.end(), nums[i]) - vals.begin() + 1;
        int W = n - x + 1;
        vector<long long> cost(W);
        long long total = 0;
        for (int i = 0; i < n; ++i) {
            upd(id[i], 1, nums[i]);
            total += nums[i];
            if (i >= x) {
                upd(id[i - x], -1, -(long long)nums[i - x]);
                total -= nums[i - x];
            }
            if (i >= x - 1) {
                int mi = kth((x + 1) / 2);
                long long med = vals[mi - 1];
                auto [c, s] = pref(mi);
                cost[i - x + 1] = med * c - s + (total - s) - med * (x - c);
            }
        }

        // dp over number of chosen windows
        const long long INF = LLONG_MAX / 4;
        vector<long long> prev(n + 1, 0), cur(n + 1, INF);
        for (int j = 1; j <= k; ++j) {
            fill(cur.begin(), cur.end(), INF);
            for (int i = 1; i <= n; ++i) {
                cur[i] = cur[i - 1];
                if (i >= x && prev[i - x] < INF)
                    cur[i] = min(cur[i], prev[i - x] + cost[i - x]);
            }
            swap(prev, cur);
        }
        return prev[n];
    }
};