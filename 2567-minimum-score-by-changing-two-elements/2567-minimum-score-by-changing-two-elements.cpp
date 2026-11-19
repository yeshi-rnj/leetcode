class Solution {
public:
    int minimizeSum(vector<int>& nums) {
        sort(nums.begin(), nums.end());
        int n = nums.size();
        int rTL   = nums[n - 3] - nums[0];
        int rSL = nums[n - 2] - nums[1];
        int rTS  = nums[n - 1] - nums[2];
        return min({rTL, rSL, rTS});
    }
};