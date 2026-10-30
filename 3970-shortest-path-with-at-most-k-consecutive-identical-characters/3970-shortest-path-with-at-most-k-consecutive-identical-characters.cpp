class Solution {
public:
    int shortestPath(int n, vector<vector<int>>& edges, string labels, int k) {
        vector<vector<pair<int,int>>> adj(n);
        for (auto& e : edges) adj[e[0]].push_back({e[1], e[2]});
        vector<int> minRun(n, INT_MAX);
        using T = tuple<long long, int, int>;
        priority_queue<T, vector<T>, greater<T>> pq;
        pq.push({0, 0, 1});
        while (!pq.empty()) {
            auto [d, u, run] = pq.top();
            pq.pop();
            if (run >= minRun[u]) continue;   
            minRun[u] = run;
            if (u == n - 1) return (int)d;   
            for (auto& [v, w] : adj[u]) {
                int nrun = (labels[u] == labels[v]) ? run + 1 : 1;
                if (nrun > k) continue;
                if (nrun >= minRun[v]) continue;   
                pq.push({d + w, v, nrun});
            }
        }
        return -1;
    }
};