class Solution {
    static const long long MOD = 1e9 + 7;
    int n;
    vector<long long> cnt, pos;
    void add(vector<long long>& t, int i, long long v) {
        for (i++; i <= n; i += i & -i) t[i] += v;
    }
    long long query(vector<long long>& t, int i) {  
        long long s = 0;
        for (i++; i > 0; i -= i & -i) s += t[i];
        return s;
    }
public:
    int sumCounts(vector<int>& nums) {
        n = nums.size();
        cnt.assign(n + 1, 0);
        pos.assign(n + 1, 0);
        vector<int> last(100001, -1);
        long long Q = 0, ans = 0;
        long long totalCnt = 0, totalPos = 0;
        for (int j = 0; j < n; j++) {
            int prev = last[nums[j]];
            long long len = j - prev;
            long long c = totalCnt - (prev >= 0 ? query(cnt, prev) : 0);
            long long s = totalPos - (prev >= 0 ? query(pos, prev) : 0);
            long long R = (s - (long long)prev * c) % MOD;
            Q = (Q + 2 * R + len) % MOD;
            ans = (ans + Q) % MOD;

            if (prev >= 0) {
                add(cnt, prev, -1);
                add(pos, prev, -prev);
                totalCnt--;
                totalPos -= prev;
            }
            add(cnt, j, 1);
            add(pos, j, j);
            totalCnt++;
            totalPos += j;
            last[nums[j]] = j;
        }
        return (int)ans;
    }
};