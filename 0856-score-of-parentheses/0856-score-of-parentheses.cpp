class Solution {
public:
    int scoreOfParentheses(string s) {
        int d = 0;  
        int t = 0;  
        for (int i = 0; i < (int)s.size(); ++i) {
            if (s[i] == '(') {
                ++d;
            } else {
                --d;
                if (s[i - 1] == '(') {
                    t += (1 << d);  
                }
            }
        }
        return t;
    }
};