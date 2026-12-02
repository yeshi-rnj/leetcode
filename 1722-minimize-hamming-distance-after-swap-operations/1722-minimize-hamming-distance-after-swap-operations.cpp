class Solution {
    vector<int> parent, rnk;
    int find(int x) {
        while (parent[x] != x) {
            parent[x] = parent[parent[x]];
            x = parent[x];
        }
        return x;
    }
    void unite(int a, int b) {
        int ra = find(a), rb = find(b);
        if (ra == rb) return;
        if (rnk[ra] < rnk[rb]) swap(ra, rb);
        parent[rb] = ra;
        if (rnk[ra] == rnk[rb]) rnk[ra]++;
    }

public:
    int minimumHammingDistance(vector<int>& source, vector<int>& target,
                               vector<vector<int>>& allowedSwaps) {
        int n = source.size();
        parent.resize(n);
        rnk.assign(n, 0);
        iota(parent.begin(), parent.end(), 0);
        for (auto& e : allowedSwaps) unite(e[0], e[1]);
        vector<unordered_map<int, int>> cnt(n);
        for (int i = 0; i < n; i++)
            cnt[find(i)][source[i]]++;
        int matches = 0;
        for (int i = 0; i < n; i++) {
            auto& mp = cnt[find(i)];
            auto it = mp.find(target[i]);
            if (it != mp.end() && it->second > 0) {
                it->second--;
                matches++;
            }
        }
        return n - matches;
    }
};