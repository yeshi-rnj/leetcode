class Solution {
public:
    int sumCounts(vector<int>& nums) {
        int n = nums.size();
        vector<int> cnt(n, 0);
        int pos[101];    
        for (int v = 0; v <= 100; v++) pos[v] = n;  
        int result = 0;
        for (int i = n - 1; i >= 0; i--) {
            int nx = pos[nums[i]];
            for (int j = i; j < n; j++) cnt[j]++;
            for (int j = nx; j < n; j++) cnt[j]--;
            pos[nums[i]] = i;
            for (int j = i; j < n; j++) result += cnt[j] * cnt[j];
        }
        return result;
    }
};