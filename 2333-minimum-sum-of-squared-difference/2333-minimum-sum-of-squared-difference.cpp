class Solution {
public:
    long long minSumSquareDiff(vector<int>& nums1, vector<int>& nums2, int k1, int k2) {
        int n = nums1.size();
        long long k = (long long)k1 + k2;
        vector<long long> d(n);
        long long mx = 0;
        for (int i = 0; i < n; i++) {
            d[i] = abs(nums1[i] - nums2[i]);
            mx = max(mx, d[i]);
        }
        auto cost = [&](long long T) {
            long long c = 0;
            for (long long x : d) if (x > T) c += x - T;
            return c;
        };
        long long lo = 0, hi = mx;
        while (lo < hi) {
            long long mid = (lo + hi) / 2;
            if (cost(mid) <= k) hi = mid;
            else lo = mid + 1;
        }
        long long T = lo;
        if (T == 0) return 0;
        long long rem = k - cost(T);
        long long cnt = 0, ans = 0;
        for (long long x : d) {
            if (x >= T) cnt++;
            else ans += x * x;
        }
        ans += (cnt - rem) * T * T + rem * (T - 1) * (T - 1);
        return ans;
    }
};