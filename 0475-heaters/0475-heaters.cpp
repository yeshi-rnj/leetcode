class Solution {
public:
    int findRadius(vector<int>& h, vector<int>& H) {
        int ans = 0;
        for (int i = 0; i < h.size(); ++i) {
            int mn = 1000000007;
            for (int j = 0; j < H.size(); ++j)
                mn = min(abs(H[j] - h[i]), mn);
            ans = max(ans, mn);
        }
        return ans;
    }
};