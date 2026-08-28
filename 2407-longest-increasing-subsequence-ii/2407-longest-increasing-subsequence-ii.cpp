class Solution {
public:
    vector<int> tree;

    // Query maximum value in range [ql, qr]
    int query(int node, int l, int r, int ql, int qr) {

        // No overlap
        if (qr < l || r < ql) {
            return 0;
        }

        // Complete overlap
        if (ql <= l && r <= qr) {
            return tree[node];
        }

        int mid = (l + r) / 2;

        int leftMax = query(node * 2, l, mid, ql, qr);
        int rightMax = query(node * 2 + 1, mid + 1, r, ql, qr);

        return max(leftMax, rightMax);
    }

    // Update position index with value
    void update(int node, int l, int r, int index, int value) {

        if (l == r) {
            tree[node] = max(tree[node], value);
            return;
        }

        int mid = (l + r) / 2;

        if (index <= mid) {
            update(node * 2, l, mid, index, value);
        } else {
            update(node * 2 + 1, mid + 1, r, index, value);
        }

        tree[node] = max(tree[node * 2], tree[node * 2 + 1]);
    }

    int lengthOfLIS(vector<int>& nums, int k) {

        int maxValue = 100000;

        tree.resize(4 * (maxValue + 1), 0);

        int answer = 0;

        for (int x : nums) {

            // Previous value must be:
            // x-k <= previous < x

            int left = max(1, x - k);
            int right = x - 1;

            int best = 0;

            if (left <= right) {
                best = query(
                    1,
                    1,
                    maxValue,
                    left,
                    right
                );
            }

            // Current element can start a subsequence
            int current = best + 1;

            // Store the best subsequence ending at x
            update(
                1,
                1,
                maxValue,
                x,
                current
            );

            answer = max(answer, current);
        }

        return answer;
    }
};