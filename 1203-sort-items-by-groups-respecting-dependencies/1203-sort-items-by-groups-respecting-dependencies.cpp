class Solution {
public:
    vector<int> topo(int cnt, vector<vector<int>>& adj, vector<int>& indeg) {
        vector<int> order;
        for (int i = 0; i < cnt; i++)
            if (!indeg[i]) order.push_back(i);
        for (int i = 0; i < (int)order.size(); i++)
            for (int v : adj[order[i]])
                if (--indeg[v] == 0) order.push_back(v);
        return order.size() == cnt ? order : vector<int>();
    }
    vector<int> sortItems(int n, int m, vector<int>& group, vector<vector<int>>& before) {
        for (int i = 0; i < n; i++)
            if (group[i] == -1) group[i] = m++;
        vector<vector<int>> itemAdj(n), groupAdj(m);
        vector<int> itemIn(n), groupIn(m);
        for (int i = 0; i < n; i++)
            for (int b : before[i]) {
                itemAdj[b].push_back(i);
                itemIn[i]++;
                if (group[b] != group[i]) {
                    groupAdj[group[b]].push_back(group[i]);
                    groupIn[group[i]]++;
                }
            }
        vector<int> items = topo(n, itemAdj, itemIn);
        vector<int> groups = topo(m, groupAdj, groupIn);
        if (items.empty() || groups.empty()) return {};
        vector<vector<int>> bucket(m);
        for (int x : items) bucket[group[x]].push_back(x);

        vector<int> res;
        for (int g : groups)
            for (int x : bucket[g]) res.push_back(x);
        return res;
    }
};