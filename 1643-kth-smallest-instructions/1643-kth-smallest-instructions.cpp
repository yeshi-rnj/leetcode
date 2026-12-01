class Solution {
public:
    string kthSmallestPath(vector<int>& destination, int k) {
        int v = destination[0], h = destination[1];
        int C[31][31] = {};
        for (int i = 0; i <= 30; i++) {
            C[i][0] = 1;
            for (int j = 1; j <= i; j++)
                C[i][j] = C[i - 1][j - 1] + C[i - 1][j];
        }
        string res;
        while (h > 0 || v > 0) {
            if (h == 0) {
                res += 'V';
                v--;
                continue;
            }
            int cnt = C[h - 1 + v][v];
            if (k <= cnt) {
                res += 'H';
                h--;
            } else {
                k -= cnt;
                res += 'V';
                v--;
            }
        }
        return res;
    }
};