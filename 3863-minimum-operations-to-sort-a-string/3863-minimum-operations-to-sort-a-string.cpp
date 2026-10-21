class Solution {
public:
    int minOperations(string s) {
        int n = s.size();
        string t = s;
        sort(t.begin(), t.end());
        if (s == t) return 0;
        if (n == 2) return -1;
        char mn = t[0], mx = t[n - 1];
        if (s[0] == mn || s[n - 1] == mx) return 1;
        int cntMax = 0, cntMin = 0;
        for (char c : s) {
            if (c == mx) cntMax++;
            if (c == mn) cntMin++;
        }
        if (s[0] == mx && s[n - 1] == mn && cntMax == 1 && cntMin == 1) return 3;
        return 2;
    }
};