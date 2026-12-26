class Solution {
public:
    int totalNQueens(int n) {
         full = (1 << n) - 1;
        return dfs(0, 0, 0);
    }
private:
    int full;
    int dfs(int cols, int d1, int d2) {
        if (cols == full) return 1;
        int count = 0;
        int avail = full & ~(cols | d1 | d2);
        while (avail) {
            int bit = avail & -avail;   
            avail -= bit;
            count += dfs(cols | bit, ((d1 | bit) << 1) & full, (d2 | bit) >> 1);
        }
        return count;
    }
};