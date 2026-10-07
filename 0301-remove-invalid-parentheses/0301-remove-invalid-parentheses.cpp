class Solution {
public:
    vector<string> removeInvalidParentheses(string s) {
        int left = 0, right = 0;
        for (char c : s) {
            if (c == '(') left++;
            else if (c == ')') {
                if (left > 0) left--;
                else right++;
            }
        }
        unordered_set<string> res;
        string cur;
        dfs(s, 0, left, right, 0, cur, res);
        return vector<string>(res.begin(), res.end());
    }

private:
    void dfs(const string& s, int idx, int left, int right, int balance,
             string& cur, unordered_set<string>& res) {
        if (balance < 0) return;
        if (idx == (int)s.size()) {
            if (left == 0 && right == 0 && balance == 0) res.insert(cur);
            return;
        }

        char c = s[idx];
        if (c == '(' || c == ')') {
            int j = idx;
            while (j < (int)s.size() && s[j] == c) j++;
            int cnt = j - idx;

            int& rem = (c == '(') ? left : right;
            for (int k = 0; k <= cnt && k <= rem; k++) {
                int keep = cnt - k;
                rem -= k;
                cur.append(keep, c);
                dfs(s, j, left, right, balance + (c == '(' ? keep : -keep), cur, res);
                cur.resize(cur.size() - keep);
                rem += k;
            }
        } else {
            cur.push_back(c);
            dfs(s, idx + 1, left, right, balance, cur, res);
            cur.pop_back();
        }
    }
};