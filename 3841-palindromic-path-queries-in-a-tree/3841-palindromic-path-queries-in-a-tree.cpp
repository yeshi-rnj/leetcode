class Solution {
    int n;
    vector<int> bit;
    void upd(int i, int v) {              
        for (; i <= n; i += i & -i) bit[i] ^= v;
    }
    int pre(int i) {                       
        int r = 0;
        for (; i > 0; i -= i & -i) r ^= bit[i];
        return r;
    }
    int range(int l, int r) { return pre(r) ^ pre(l - 1); }

public:
    vector<bool> palindromePath(int n_, vector<vector<int>>& edges, string s, vector<string>& queries) {
        n = n_;
        bit.assign(n + 1, 0);

        vector<vector<int>> adj(n);
        for (auto& e : edges) {
            adj[e[0]].push_back(e[1]);
            adj[e[1]].push_back(e[0]);
        }
        vector<int> par(n, -1), depth(n, 0), order;
        order.reserve(n);
        order.push_back(0);
        for (int i = 0; i < (int)order.size(); i++) {
            int u = order[i];
            for (int v : adj[u]) {
                if (v == par[u]) continue;
                par[v] = u;
                depth[v] = depth[u] + 1;
                order.push_back(v);
            }
        }
        vector<int> sz(n, 1), heavy(n, -1);
        for (int i = n - 1; i >= 1; i--) {
            int v = order[i], p = par[v];
            sz[p] += sz[v];
        }
        for (int i = n - 1; i >= 1; i--) {
            int v = order[i], p = par[v];
            if (heavy[p] == -1 || sz[v] > sz[heavy[p]]) heavy[p] = v;
        }
        vector<int> head(n), pos(n);
        int cur = 0;
        for (int v : order) {
            if (v == 0 || heavy[par[v]] != v) {
                for (int x = v; x != -1; x = heavy[x]) {
                    head[x] = v;
                    pos[x] = ++cur;
                }
            }
        }

        vector<int> mask(n);
        for (int i = 0; i < n; i++) {
            mask[i] = 1 << (s[i] - 'a');
            upd(pos[i], mask[i]);
        }

        vector<bool> ans;
        for (auto& q : queries) {
            istringstream iss(q);
            string type;
            iss >> type;
            if (type == "update") {
                int u;
                char c;
                iss >> u >> c;
                int nm = 1 << (c - 'a');
                int delta = mask[u] ^ nm;
                if (delta) {
                    upd(pos[u], delta);
                    mask[u] = nm;
                }
            } else {
                int u, v;
                iss >> u >> v;
                int res = 0;
                while (head[u] != head[v]) {
                    if (depth[head[u]] < depth[head[v]]) swap(u, v);
                    res ^= range(pos[head[u]], pos[u]);
                    u = par[head[u]];
                }
                if (depth[u] > depth[v]) swap(u, v);
                res ^= range(pos[u], pos[v]);
                ans.push_back((res & (res - 1)) == 0);
            }
        }
        return ans;
    }
};