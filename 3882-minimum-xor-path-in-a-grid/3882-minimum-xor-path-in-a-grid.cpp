class Solution {
    int m, n;
    vector<vector<int>>* g;
    vector<vector<bitset<1024>>> vis;
    void dfs(int i, int j, int x) {
        x ^= (*g)[i][j];
        if (vis[i][j][x]) return;
        vis[i][j][x] = true;
        if (i == m - 1 && j == n - 1) return;
        if (i + 1 < m) dfs(i + 1, j, x);
        if (j + 1 < n) dfs(i, j + 1, x);
    }
public:
    int minCost(vector<vector<int>>& grid) {
        m = grid.size();
        n = grid[0].size();
        g = &grid;
        vis.assign(m, vector<bitset<1024>>(n));
        dfs(0, 0, 0);
        for (int x = 0; x < 1024; x++)
            if (vis[m - 1][n - 1][x]) return x;
        return -1;
    }
};