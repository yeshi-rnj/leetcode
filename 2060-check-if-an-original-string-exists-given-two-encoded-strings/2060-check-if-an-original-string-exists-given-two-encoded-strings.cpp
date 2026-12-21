class Solution {
public:
    bool possiblyEquals(string s1, string s2) {
        a = s1; b = s2;
        n = a.size(); m = b.size();
        return dfs(0, 0, 0);
    }

private:
    string a, b;
    int n, m;
    unordered_map<long long, bool> memo;

    bool dfs(int i, int j, int diff) {
        if (i == n && j == m) return diff == 0;

        long long key = ((long long)i * 41 + j) * 200000LL + (diff + 100000);
        auto it = memo.find(key);
        if (it != memo.end()) return it->second;

        bool res = false;

        // s1 digit run: treat the next 1..3 digits as a number
        if (i < n && isdigit(a[i])) {
            int num = 0;
            for (int k = i; k < n && k < i + 3 && isdigit(a[k]) && !res; k++) {
                num = num * 10 + (a[k] - '0');
                res = dfs(k + 1, j, diff + num);
            }
        }
        // s2 digit run
        if (!res && j < m && isdigit(b[j])) {
            int num = 0;
            for (int k = j; k < m && k < j + 3 && isdigit(b[k]) && !res; k++) {
                num = num * 10 + (b[k] - '0');
                res = dfs(i, k + 1, diff - num);
            }
        }
        // letters
        if (!res) {
            if (diff > 0) {
                // s1 is ahead, so s2's next letter consumes one pending character
                if (j < m && isalpha(b[j])) res = dfs(i, j + 1, diff - 1);
            } else if (diff < 0) {
                if (i < n && isalpha(a[i])) res = dfs(i + 1, j, diff + 1);
            } else {
                // both at the same position: letters must match exactly
                if (i < n && j < m && isalpha(a[i]) && isalpha(b[j]) && a[i] == b[j])
                    res = dfs(i + 1, j + 1, 0);
            }
        }
        return memo[key] = res;
    }
};