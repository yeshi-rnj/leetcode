class Solution {
public:
    vector<int> busiestServers(int k, vector<int>& arrival, vector<int>& load) {
        int n = arrival.size();
        vector<int> count(k, 0);
        set<int> freeServers;
        for (int i = 0; i < k; i++) freeServers.insert(i);
        priority_queue<pair<long long, int>,
                       vector<pair<long long, int>>,
                       greater<pair<long long, int>>> busy;
        for (int i = 0; i < n; i++) {
            while (!busy.empty() && busy.top().first <= arrival[i]) {
                freeServers.insert(busy.top().second);
                busy.pop();
            }
            if (freeServers.empty()) continue;
            auto it = freeServers.lower_bound(i % k);
            if (it == freeServers.end()) it = freeServers.begin();
            int id = *it;
            freeServers.erase(it);
            count[id]++;
            busy.push({(long long)arrival[i] + load[i], id});
        }
        int maxCount = *max_element(count.begin(), count.end());
        vector<int> result;
        for (int i = 0; i < k; i++) {
            if (count[i] == maxCount) result.push_back(i);
        }
        return result;
    }
};