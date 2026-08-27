class Solution {
public:
    vector<double> medianSlidingWindow(vector<int>& nums, int k) {
        
        multiset<long long> left, right;
        vector<double> ans;
    
        auto balance = [&]() {
            while (left.size() > right.size() + 1) {
                auto it = prev(left.end());
                right.insert(*it);
                left.erase(it);
            }
            
            while (left.size() < right.size()) {
                auto it = right.begin();
                left.insert(*it);
                right.erase(it);
            }
        };
        for (int i = 0; i < k; i++) {
            left.insert(nums[i]);
        }
        
        balance();
        auto getMedian = [&]() -> double {
            if (k % 2 == 1) {
                return (double)*prev(left.end());
            }
            else {
                long long a = *prev(left.end());
                long long b = *right.begin();
                return (a + b) / 2.0;
            }
        };
        
        ans.push_back(getMedian());
        for (int i = k; i < nums.size(); i++) {

            int outgoing = nums[i - k];
            
            auto it = left.find(outgoing);
            
            if (it != left.end()) {
                left.erase(it);
            }
            else {
                it = right.find(outgoing);
                right.erase(it);
            }
            
            if (!left.empty() && nums[i] <= *prev(left.end())) {
                left.insert(nums[i]);
            }
            else {
                right.insert(nums[i]);
            }
            balance();
            ans.push_back(getMedian());
        }
        
        return ans;
    }
};