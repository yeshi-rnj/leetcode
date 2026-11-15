class Solution {
public:
    int numOfSubarrays(vector<int>& arr) {
        const int MOD = 1e9 + 7;
        long long even = 1, odd = 0; 
        long long ans = 0;
        int parity = 0;              
        for (int x : arr) {
            parity = (parity + x) & 1;
            if (parity) {
                ans += even;        
                odd++;
            } else {
                ans += odd;         
                even++;
            }
            ans %= MOD;
        }return (int)ans;
    }
};