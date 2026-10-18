class Solution {
    static const long long MOD = 1e9 + 7;
public:
    int numOfWays(vector<int>& nums) {
        int n = nums.size();
        vector<int> pos(n);
        for (int i = 0; i < n; i++) pos[nums[i] - 1] = i;
        vector<int> L(n, -1), R(n, n);
        vector<int> stk;
        for (int i = 0; i < n; i++) {
            while (!stk.empty() && pos[stk.back()] > pos[i]) {
                R[stk.back()] = i;
                stk.pop_back();
            }
            L[i] = stk.empty() ? -1 : stk.back();
            stk.push_back(i);
        }
        vector<long long> inv(n + 2, 1);
        for (int i = 2; i <= n; i++)
            inv[i] = (MOD - (MOD / i) * inv[MOD % i] % MOD) % MOD;

        long long ways = 1;
        for (int i = 1; i <= n; i++) ways = ways * i % MOD;
        for (int i = 0; i < n; i++) {
            int size = R[i] - L[i] - 1;
            ways = ways * inv[size] % MOD;
        }
        return (int)((ways - 1 + MOD) % MOD);
    }
};