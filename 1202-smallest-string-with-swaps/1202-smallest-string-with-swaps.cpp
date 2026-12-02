class Solution {
public:
    string smallestStringWithSwaps(string s, vector<vector<int>>& pairs) {
        int n = s.size();
        vector<vector<int>> adj(n);
        for (auto& p : pairs) {
            adj[p[0]].push_back(p[1]);
            adj[p[1]].push_back(p[0]);
        }
        vector<bool> visited(n, false);
        for (int i = 0; i < n; i++) {
            if (visited[i]) continue;
            vector<int> indices;
            queue<int> q;
            q.push(i);
            visited[i] = true;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                indices.push_back(u);
                for (int v : adj[u]) {
                    if (!visited[v]) {
                        visited[v] = true;
                        q.push(v);
                    }
                }
            }
            string chars;
            chars.reserve(indices.size());
            for (int idx : indices) chars.push_back(s[idx]);
            sort(indices.begin(), indices.end());
            sort(chars.begin(), chars.end());
            for (size_t k = 0; k < indices.size(); k++)
                s[indices[k]] = chars[k];
        }

        return s;
    }
};