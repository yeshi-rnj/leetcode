class Solution {
public:
    int minMoves2(vector<int>& nums) {
        int n = nums.size();
        nth_element(nums.begin(), nums.begin() + n / 2, nums.end());
        long long med = nums[n / 2];
        long long total = 0;
        for (int x : nums) total += llabs((long long)x - med);
        return (int)total;
    }
};