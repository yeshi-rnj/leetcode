class Solution {
public:
    vector<vector<string>> solveNQueens(int n) {
        vector<vector<string>> res;
        vector<string> board(n, string(n, '.'));
        vector<bool> col(n, false), diag1(2 * n - 1, false), diag2(2 * n - 1, false);
        dfs(0, n, board, col, diag1, diag2, res);
        return res;
    }

private:
    void dfs(int r, int n, vector<string>& board, vector<bool>& col,
             vector<bool>& diag1, vector<bool>& diag2, vector<vector<string>>& res) {
        if (r == n) {
            res.push_back(board);
            return;
        }
        for (int c = 0; c < n; c++) {
            if (col[c] || diag1[r + c] || diag2[r - c + n - 1]) continue;

            board[r][c] = 'Q';
            col[c] = diag1[r + c] = diag2[r - c + n - 1] = true;

            dfs(r + 1, n, board, col, diag1, diag2, res);

            board[r][c] = '.';
            col[c] = diag1[r + c] = diag2[r - c + n - 1] = false;
        }
    }
};