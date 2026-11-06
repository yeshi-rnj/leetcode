class Solution {
public:
    vector<int> countServers(int n, vector<vector<int>>& logs, int x, vector<int>& queries) {
        const int INF = INT_MAX / 2;
        int q = queries.size();
        vector<int> sq(queries);
        sort(sq.begin(), sq.end());
        vector<int> diff(q + 1, 0);
        auto addRange = [&](int l, int r) {
            if (l > r) return;
            int lo = lower_bound(sq.begin(), sq.end(), l) - sq.begin();
            int hi = upper_bound(sq.begin(), sq.end(), r) - sq.begin();
            if (lo >= hi) return;
            diff[lo]++;
            diff[hi]--;
        };

        // group request times by server
        vector<vector<int>> times(n + 1);
        for (auto& lg : logs) times[lg[0]].push_back(lg[1]);

        for (int s = 1; s <= n; s++) {
            auto& t = times[s];
            if (t.empty()) {
                addRange(0, INF);                         
                continue;
            }
            sort(t.begin(), t.end());
            addRange(0, t[0] - 1);                         
            for (size_t i = 0; i + 1 < t.size(); i++)
                addRange(t[i] + x + 1, t[i + 1] - 1);      
            addRange(t.back() + x + 1, INF);               
        }
        for (int i = 1; i < q; i++) diff[i] += diff[i - 1];

        vector<int> ans(q);
        for (int i = 0; i < q; i++) {
            int idx = lower_bound(sq.begin(), sq.end(), queries[i]) - sq.begin();
            ans[i] = diff[idx];
        }
        return ans;
    }
};