class Solution {
public:
    int largestRectangleArea(vector<int>& heights) {
        int n = heights.size();
        stack<int> stk;
        int best = 0;
        for (int i = 0; i <= n; i++) {
            int cur = (i == n) ? 0 : heights[i];
            while (!stk.empty() && heights[stk.top()] >= cur) {
                int h = heights[stk.top()];
                stk.pop();
                int left = stk.empty() ? -1 : stk.top();
                int width = i - left - 1;
                best = max(best, h * width);
            }
            stk.push(i);
        }
        return best;
    }
};