class Solution {
public:
    int minMoves(vector<int>& nums) {
        long long mn = *min_element(nums.begin(), nums.end());
        long long total = 0;
        for (int x : nums) total += x - mn;
        return (int)total;
    }
};