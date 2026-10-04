class Solution {
public:
    bool checkValidString(string s) {
        int n = s.size();
        int pending = 0;
        for (int i = 0; i < n; ++i) {
            if (s[i] == ')') {
                --pending;
            } else {
                ++pending;        
            }
            if (pending < 0) return false;  
        }
        pending = 0;
        for (int i = n - 1; i >= 0; --i) {
            if (s[i] == '(') {
                --pending;
            } else {
                ++pending;      
            }
            if (pending < 0) return false;  
        }
        return true;
    }
};