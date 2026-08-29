class Solution {
public:
    int m, n;
    int totalEmpty;
    int ans = 0;

    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};

    void dfs(vector<vector<int>>& grid, int x, int y, int count) {
        if (grid[x][y] == 2) {
            if (count == totalEmpty)
                ans++;

            return;
        }
        grid[x][y] = -1;
        for (int d = 0; d < 4; d++) {

            int nx = x + dx[d];
            int ny = y + dy[d];
            if (nx >= 0 && nx < m &&
                ny >= 0 && ny < n &&
                grid[nx][ny] != -1) {

                dfs(grid, nx, ny, count + 1);
            }
        }
        grid[x][y] = 0;
    }

    int uniquePathsIII(vector<vector<int>>& grid) {

        m = grid.size();
        n = grid[0].size();

        int startX = 0;
        int startY = 0;

        totalEmpty = 0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {

                if (grid[i][j] != -1)
                    totalEmpty++;

                if (grid[i][j] == 1) {
                    startX = i;
                    startY = j;
                }
            }
        }
        dfs(grid, startX, startY, 1);

        return ans;
    }
};