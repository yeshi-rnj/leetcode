class Solution {
public:
    vector<vector<int>> validArrangement(vector<vector<int>>& pairs) {
         int m = pairs.size();
        unordered_map<int, int> id;
        vector<int> val;
        auto getId = [&](int x) {
            auto it = id.find(x);
            if (it != id.end()) return it->second;
            int k = val.size();
            id[x] = k;
            val.push_back(x);
            return k;
        };
        vector<pair<int,int>> edges(m);
        for (int i = 0; i < m; i++) {
            edges[i] = {getId(pairs[i][0]), getId(pairs[i][1])};
        }
        int n = val.size();
        vector<vector<int>> adj(n);      
        vector<int> diff(n, 0);         
        for (int i = 0; i < m; i++) {
            adj[edges[i].first].push_back(i);
            diff[edges[i].first]++;
            diff[edges[i].second]--;
        }
        int start = edges[0].first;
        for (int i = 0; i < n; i++) {
            if (diff[i] == 1) {
                start = i;
                break;
            }
        }
        vector<int> order;               
        vector<pair<int,int>> stk;
        stk.push_back({start, -1});
        while (!stk.empty()) {
            int u = stk.back().first;
            if (!adj[u].empty()) {
                int e = adj[u].back();
                adj[u].pop_back();
                stk.push_back({edges[e].second, e});
            } else {
                int e = stk.back().second;
                stk.pop_back();
                if (e != -1) order.push_back(e);
            }
        }
        reverse(order.begin(), order.end());

        vector<vector<int>> result;
        result.reserve(m);
        for (int e : order) result.push_back(pairs[e]);
        return result;
    }
};