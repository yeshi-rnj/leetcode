class Solution {
public:
    int climbStairs(int n, vector<int>& costs) {
        const long long INF = LLONG_MAX / 4;
        long long a = INF, b = INF, c = 0;
        for (int j = 1; j <= n; j++) {
            long long cur = c + 1;                       
            cur = min(cur, b + 4);                      
            cur = min(cur, a + 9);
            cur += costs[j - 1];                      
            a = b;
            b = c;
            c = cur;
        }
        return c;
    }
};