class Solution {
public:
    int minDays(vector<int>& bloomDay, int m, int k) {
        int n = bloomDay.size();

        
        if ((long long)m * k > n)
            return -1;

        int low = 1;
        int high = *max_element(bloomDay.begin(), bloomDay.end());

        while (low < high) {
            int mid = low + (high - low) / 2;

            int bouquets = 0;
            int consecutive = 0;

            for (int day : bloomDay) {
                if (day <= mid) {
                    consecutive++;

                    if (consecutive == k) {
                        bouquets++;
                        consecutive = 0;

                        
                        if (bouquets == m)
                            break;
                    }
                } else {
                    consecutive = 0;
                }
            }

            if (bouquets >= m)
                high = mid;
            else
                low = mid + 1;
        }

        return low;
    }
};