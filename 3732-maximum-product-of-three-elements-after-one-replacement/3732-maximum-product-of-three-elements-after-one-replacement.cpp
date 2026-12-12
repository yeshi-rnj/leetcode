class Solution {
public:
    long long maxProduct(vector<int>& nums) {
        int n = nums.size();
        const long long M = 100000;
        vector<int> idx(n);
        iota(idx.begin(), idx.end(), 0);
        sort(idx.begin(), idx.end(), [&](int a, int b) { return nums[a] < nums[b]; });
        vector<int> cand;
        for (int k = 0; k < min(3, n); k++) cand.push_back(idx[k]);
        for (int k = max(3, n - 3); k < n; k++) cand.push_back(idx[k]);
        vector<int> options = cand;
        if (n > (int)cand.size()) options.push_back(-1); 
        long long ans = LLONG_MIN;
        for (int ex : options) {
            vector<long long> vals;
            for (int c : cand) if (c != ex) vals.push_back(nums[c]);
            long long mx = LLONG_MIN, mn = LLONG_MAX;
            for (int i = 0; i < (int)vals.size(); i++)
                for (int j = i + 1; j < (int)vals.size(); j++) {
                    long long p = vals[i] * vals[j];
                    mx = max(mx, p);
                    mn = min(mn, p);
                }
            if (mx == LLONG_MIN) continue; 
            ans = max(ans, max(M * mx, -M * mn));
        }
        return ans;
    }
};