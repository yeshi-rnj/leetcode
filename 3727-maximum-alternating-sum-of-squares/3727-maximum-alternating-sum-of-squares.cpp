class Solution {
public:
    long long maxAlternatingSum(vector<int>& nums) {
        int n = nums.size();
        int k = (n + 1) / 2;
        priority_queue<long long, vector<long long>, greater<long long>> minHeap;
        long long score = 0;
        for (int x : nums) {
            long long sq = 1LL * x * x;
            minHeap.push(sq);
            score += sq;
            if ((int)minHeap.size() > k) {
                long long smallest = minHeap.top();
                minHeap.pop();
                score -= 2 * smallest;
            }
        }
        return score;
    }
};