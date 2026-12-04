class Solution {
public:
    bool canTransform(string start, string result) {
         int n = start.size(), i = 0, j = 0;
        while (true) {
            while (i < n && start[i] == 'X') i++;
            while (j < n && result[j] == 'X') j++;
            if (i == n || j == n) return i == n && j == n;
            if (start[i] != result[j]) return false;
            if (start[i] == 'L' && i < j) return false;  
            if (start[i] == 'R' && i > j) return false;  
            i++; j++;
        }
    }
};