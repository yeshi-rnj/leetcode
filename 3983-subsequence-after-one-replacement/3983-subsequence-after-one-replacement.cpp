class Solution {
public:
    bool canMakeSubsequence(string s, string t) {
        int m = s.size(), n = t.size();
        const int INF = n + 1;
        vector<int> pre(m + 1, INF);
        pre[0] = 0;
        for (int i = 0, j = 0; i < m; i++) {
            while (j < n && t[j] != s[i]) j++;
            if (j == n) break;
            pre[i + 1] = ++j;
        }
        if (pre[m] <= n) return true; 
        vector<int> suf(m + 1, -1);
        suf[m] = n;
        for (int i = m - 1, j = n - 1; i >= 0; i--) {
            while (j >= 0 && t[j] != s[i]) j--;
            if (j < 0) break;
            suf[i] = j--;
        }
        for (int i = 0; i < m; i++) {
            if (pre[i] <= n && suf[i + 1] >= 0 && pre[i] < suf[i + 1]) return true;
        }
        return false;
    }
};