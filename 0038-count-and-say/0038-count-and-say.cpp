class Solution {
public:
    string countAndSay(int n) {
        string cur = "1";
        for (int k = 2; k <= n; k++) {
            string next;
            for (int i = 0; i < (int)cur.size(); ) {
                int j = i;
                while (j < (int)cur.size() && cur[j] == cur[i]) j++;
                next += to_string(j - i);
                next += cur[i];
                i = j;
            }
            cur = move(next);
        }
        return cur;
    }
};