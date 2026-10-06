class Solution {
    public int mySqrt(int X) {
        if(X == 0) 
           return X;

        int ans = 1;
        long x = (long)X;

        for(long i = 1; i <= x; ++i) {
            if(i*i < x) {
                ans = (int)i;
            } 

            if(i * i > x) 
                break;

            if(i * i == x) 
                return (int)i;     
        }

        return ans;
    }
}