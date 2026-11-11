class Solution {
public:
    long long minimumCost(int cost1, int cost2, int costBoth, int need1, int need2) {
         auto f = [&](long long k) -> long long {
            long long r1 = max(0LL, (long long)need1 - k);
            long long r2 = max(0LL, (long long)need2 - k);
            return k * costBoth + r1 * cost1 + r2 * cost2;
        };
        long long lo = min(need1, need2);
        long long hi = max(need1, need2);
        long long ans = f(0);
        ans = min(ans, f(lo));
        ans = min(ans, f(hi));
        return ans;
    }
};