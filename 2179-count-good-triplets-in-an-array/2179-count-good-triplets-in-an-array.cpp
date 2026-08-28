class Solution {
public:
    // Fenwick Tree
    class BIT {
    public:
        int n;
        vector<int> tree;

        BIT(int n) {
            this->n = n;
            tree.resize(n + 1, 0);
        }

        void update(int index, int value) {
            index++;  // Convert to 1-based indexing

            while (index <= n) {
                tree[index] += value;
                index += index & -index;
            }
        }

        int query(int index) {
            index++;  // Convert to 1-based indexing

            int sum = 0;

            while (index > 0) {
                sum += tree[index];
                index -= index & -index;
            }

            return sum;
        }
    };

    long long goodTriplets(vector<int>& nums1, vector<int>& nums2) {
        int n = nums1.size();

        // pos[value] = position of value in nums2
        vector<int> pos(n);

        for (int i = 0; i < n; i++) {
            pos[nums2[i]] = i;
        }

        // Convert nums1 into positions according to nums2
        vector<int> arr(n);

        for (int i = 0; i < n; i++) {
            arr[i] = pos[nums1[i]];
        }

        /*
            Now we need to count increasing subsequences
            of length 3 in arr.
        */

        // left[i] = number of elements before i
        // that are smaller than arr[i]
        vector<long long> left(n);

        BIT bit1(n);

        for (int i = 0; i < n; i++) {
            left[i] = bit1.query(arr[i] - 1);
            bit1.update(arr[i], 1);
        }

        // right[i] = number of elements after i
        // that are greater than arr[i]
        vector<long long> right(n);

        BIT bit2(n);

        for (int i = n - 1; i >= 0; i--) {
            long long total = n - 1 - i;

            long long smallerOrEqual = bit2.query(arr[i]);

            right[i] = total - smallerOrEqual;

            bit2.update(arr[i], 1);
        }

        // Choose i as the middle element.
        // left[i] choices for x
        // right[i] choices for z
        for (int i = 0; i < n; i++) {
        
        }

        long long ans = 0;

        for (int i = 0; i < n; i++) {
            ans += left[i] * right[i];
        }

        return ans;
    }
};