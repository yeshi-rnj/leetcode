class Solution {
public:
    static const int MOD = 1000000007;

    class FenwickTree {
    public:
        vector<int> tree;
        int n;

        FenwickTree(int n) {
            this->n = n;
            tree.resize(n + 1, 0);
        }
        void update(int index, int value) {
            while (index <= n) {
                tree[index] += value;
                index += index & -index;
            }
        }
        int query(int index) {
            int sum = 0;

            while (index > 0) {
                sum += tree[index];
                index -= index & -index;
            }

            return sum;
        }
    };

    int createSortedArray(vector<int>& instructions) {
        int n = instructions.size();
        int maxValue = 100000;

        FenwickTree bit(maxValue);

        long long ans = 0;

        for (int i = 0; i < n; i++) {

            int x = instructions[i];
            int less = bit.query(x - 1);
            int lessOrEqual = bit.query(x);
            int greater = i - lessOrEqual;
            int cost = min(less, greater);
            ans = (ans + cost) % MOD;
            bit.update(x, 1);
        }

        return ans;
    }
};