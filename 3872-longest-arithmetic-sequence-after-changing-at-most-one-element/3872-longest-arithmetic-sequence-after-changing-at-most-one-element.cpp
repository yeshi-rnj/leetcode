class Solution {
public:
    int longestArithmetic(vector<int>& nums) {
         int n = nums.size();
        vector<int> A(n, 1), B(n, 1);
        A[1] = 2;
        for (int i = 2; i < n; i++)
            A[i] = (nums[i] - nums[i - 1] == nums[i - 1] - nums[i - 2]) ? A[i - 1] + 1 : 2;
        B[n - 2] = 2;
        for (int i = n - 3; i >= 0; i--)
            B[i] = (nums[i + 1] - nums[i] == nums[i + 2] - nums[i + 1]) ? B[i + 1] + 1 : 2;
        int ans = 0;
        for (int i = 0; i < n; i++) ans = max(ans, A[i]);
        for (int i = 0; i < n; i++) {
            if (i > 0) ans = max(ans, A[i - 1] + 1);
            if (i < n - 1) ans = max(ans, B[i + 1] + 1);
            if (i > 0 && i < n - 1) {
                int gap = nums[i + 1] - nums[i - 1];
                if (gap % 2 == 0) {
                    int d = gap / 2;
                    int left = 1, right = 1;
                    if (i - 1 >= 1 && nums[i - 1] - nums[i - 2] == d) left = A[i - 1];
                    if (i + 2 < n && nums[i + 2] - nums[i + 1] == d) right = B[i + 1];
                    ans = max(ans, left + 1 + right);
                }
            }
        }
        return ans;
    }
};