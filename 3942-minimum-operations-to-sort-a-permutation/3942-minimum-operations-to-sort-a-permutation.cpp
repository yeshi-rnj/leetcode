class Solution {
public:
    int minOperations(vector<int>& nums) {
        int n = nums.size();
        int p = find(nums.begin(), nums.end(), 0) - nums.begin();
        bool asc = true, desc = true;
        for (int i = 0; i < n; i++) {
            if (nums[(p + i) % n] != i) asc = false;
            if (nums[((p - i) % n + n) % n] != i) desc = false;
            if (!asc && !desc) return -1;
        }
        int best = INT_MAX;
        if (asc) {
            best = min(best, p);
            if (p > 0) best = min(best, n - p + 2);
        }
        if (desc) {
            best = min(best, 1 + (n - 1 - p));
            best = min(best, (p + 1) % n + 1);
        }
        return best;
    }
};