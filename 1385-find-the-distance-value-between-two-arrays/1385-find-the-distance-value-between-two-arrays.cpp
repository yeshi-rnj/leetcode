class Solution {
public:
    int findTheDistanceValue(vector<int>& arr1, vector<int>& arr2, int d) {
        const int OFFSET = 1000;          
        const int SIZE = 2001 + 2;       
        vector<int> diff(SIZE + 1, 0);   
        for (int x : arr2) {
            int lo = max(-1000, x - d) + OFFSET;
            int hi = min(1000, x + d) + OFFSET;
            diff[lo] += 1;
            diff[hi + 1] -= 1;
        }
        vector<int> covered(SIZE, 0);
        int running = 0;
        for (int i = 0; i < SIZE; ++i) {
            running += diff[i];
            covered[i] = running;
        }
        int result = 0;
        for (int x : arr1) {
            if (covered[x + OFFSET] == 0) ++result;
        }
        return result;
    }
};