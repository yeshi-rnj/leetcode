class Solution {
public:
    bool matchReplacement(string s, string sub, vector<vector<char>>& mappings) {
        bool canMap[128][128] = {};
        for (auto& m : mappings) {
            canMap[(int)m[0]][(int)m[1]] = true;
        }
        int n = s.size(), k = sub.size();
        for (int i = 0; i + k <= n; i++) {
            bool ok = true;
            for (int j = 0; j < k; j++) {
                char a = sub[j], b = s[i + j];
                if (a != b && !canMap[(int)a][(int)b]) {
                    ok = false;
                    break;
                }
            }
            if (ok) return true;
        }
        return false;
    }
};