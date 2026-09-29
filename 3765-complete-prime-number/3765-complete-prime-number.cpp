class Solution {
    bool isPrime(long long n) {
        if (n < 2) return false;
        if (n < 4) return true;
        if (n % 2 == 0 || n % 3 == 0) return false;
        for (long long i = 5; i * i <= n; i += 6) {
            if (n % i == 0 || n % (i + 2) == 0) return false;
        }
        return true;
    }
public:
    bool completePrime(int num) {
        string s = to_string(num);
        int n = s.size();
        for (int k = 1; k <= n; k++) {
            long long pre = stoll(s.substr(0, k));
            if (!isPrime(pre)) return false;
            long long suf = stoll(s.substr(n - k, k));
            if (!isPrime(suf)) return false;
        }
        return true;
    }
};