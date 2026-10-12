class Solution {
public:
    int maxSum(vector<int>& nums, int k) {
        const long long MOD = 1000000007LL;

        vector<long long> cnt(30, 0);
        for (int x : nums)
            for (int b = 0; b < 30; b++)
                if ((x >> b) & 1) cnt[b]++;
        long long ans = 0;
        for (int b = 0; b < 30; b++) {
            if (cnt[b] == 0) continue;
            for (int c = 0; c < 30; c++) {
                if (cnt[c] == 0) continue;
                long long times = min({cnt[b], cnt[c], (long long)k});
                long long weight = (1LL << (b + c)) % MOD;   
                ans = (ans + weight * (times % MOD)) % MOD;
            }
        }
        return (int)ans;
    }
};