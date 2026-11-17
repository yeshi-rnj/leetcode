
class Solution {
public:
    int n;
    vector<vector<int>> memo;
    vector<vector<int>> change;
    int getCost(string &s, int l, int r) {
        int len = r - l + 1;
        int ans = INT_MAX;
        for (int d = 1; d < len; d++) {
            if (len % d != 0) continue;
            int cnt = 0;
            for (int start = 0; start < d; start++) {
                int i = l + start;
               int j = l + start + ((len - 1 - start) / d) * d;
                while (i < j) {
                    if (s[i] != s[j]) cnt++;
                    i += d;
                    j -= d;
                }
            }
            ans = min(ans, cnt);
        }
        return ans;
    }
    int solve(int pos, int k, string &s) {
        if (k == 0)
            return pos == n ? 0 : 1e9;

        if (n - pos < 2 * k)
            return 1e9;
        if (memo[pos][k] != -1)
            return memo[pos][k];
        int ans = 1e9;
        for (int end = pos + 1; end <= n - 2 * k + 1; end++) {
            int curr = change[pos][end];
            ans = min(ans, curr + solve(end + 1, k - 1, s));
        }
        return memo[pos][k] = ans;
    }
    int minimumChanges(string s, int k) {
        n = s.size();
        change.assign(n, vector<int>(n, 0));
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                change[i][j] = getCost(s, i, j);
            }
        }
        memo.assign(n, vector<int>(k + 1, -1));
        return solve(0, k, s);
    }
};
