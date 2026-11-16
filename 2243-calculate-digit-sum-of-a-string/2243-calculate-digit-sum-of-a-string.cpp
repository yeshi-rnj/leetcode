class Solution {
public:
    string digitSum(string s, int k) {
         while (s.length() > k) {
            string next = "";
            for (size_t i = 0; i < s.length(); i += k) {
                int sum = 0;
                for (size_t j = i; j < i + k && j < s.length(); j++) {
                    sum += s[j] - '0';
                }
                next += to_string(sum);
            }
            s = next;
        }
        return s;
    }
};