class Solution {
public:
    int minAddToMakeValid(string s) {
        int h = 0; 
        int l = 0;   
        for (char c : s) {
            h += (c == '(') ? 1 : -1;
            if (h < l) l = h;
        }
        int r = -l;             
        int fh = h + r;
        return r + fh;      
    }
};