class Solution {
public:
    vector<int> findSubtreeSizes(vector<int>& parent, string s) {
        int n = parent.size();
        vector<vector<int>> g(n);
        for (int i = 1; i < n; i++) g[parent[i]].push_back(i);
        vector<int> newParent(parent.begin(), parent.end());
        int last[26];
        fill(last, last + 26, -1);
        struct Frame { int node; int idx; int saved; };
        vector<Frame> st;
        {
            int c = s[0] - 'a';
            st.push_back({0, 0, last[c]});
            last[c] = 0;
        }
        while (!st.empty()) {
            Frame &f = st.back();
            int u = f.node;
            if (f.idx < (int)g[u].size()) {
                int v = g[u][f.idx++];
                int c = s[v] - 'a';
                if (last[c] != -1) newParent[v] = last[c];
                st.push_back({v, 0, last[c]});
                last[c] = v;
            } else {
                last[s[u] - 'a'] = f.saved; 
                st.pop_back();
            }
        }
        vector<vector<int>> ng(n);
        for (int i = 1; i < n; i++) ng[newParent[i]].push_back(i);
        vector<int> order;
        order.reserve(n);
        vector<int> stk = {0};
        while (!stk.empty()) {
            int u = stk.back();
            stk.pop_back();
            order.push_back(u);
            for (int v : ng[u]) stk.push_back(v);
        }
        vector<int> ans(n, 1);
        for (int i = n - 1; i > 0; i--) {
            int u = order[i];
            ans[newParent[u]] += ans[u];
        }
        return ans;
    }
};