class Solution {
public:
    int sumOfSquares(vector<int>& nums) {
        int n = nums.size();
        int t = 0;
        for (int i = 1; i * i <= n; ++i) {
            if (n % i == 0) {
                int j = n / i;             
                t += nums[i - 1] * nums[i - 1];
                if (j != i) {               
                    t += nums[j - 1] * nums[j - 1];
                }
            }
        }
        return t;
    }
};