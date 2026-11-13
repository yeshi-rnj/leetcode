class Solution {
public:
    long long countNonDecreasingSubarrays(vector<int>& nums, int k) {
        int n = nums.size();
        vector<long long> pre(n + 1, 0);
        for (int i = 0; i < n; i++) pre[i + 1] = pre[i] + nums[i];
        auto rangeSum = [&](int a, int b) { return pre[b + 1] - pre[a]; };
        struct Seg { int s, e; long long mx; };
        deque<Seg> dq;           
        long long cost = 0, ans = 0;
        int r = n - 1;
        auto segCost = [&](const Seg& g) {
            return g.mx * (g.e - g.s + 1) - rangeSum(g.s, g.e);
        };
        for (int l = n - 1; l >= 0; l--) {
            Seg cur{l, l, (long long)nums[l]};
            while (!dq.empty() && dq.front().mx <= nums[l]) {
                cost -= segCost(dq.front());
                cur.e = dq.front().e;
                dq.pop_front();
            }
            cost += segCost(cur);
            dq.push_front(cur);
            while (cost > k) {
                Seg &b = dq.back();
                cost -= b.mx - nums[b.e];
                b.e--;
                r--;
                if (b.e < b.s) dq.pop_back();
            }
            ans += r - l + 1;
        }
        return ans;
    }
};