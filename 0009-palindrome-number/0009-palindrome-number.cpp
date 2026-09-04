class Solution {
public:
    bool isPalindrome(int x) {
        if(x<0 || (x%10 == 0 && x!=0))
        return false;
        int revNum = 0;
        while(x>revNum){
            int ld = x % 10;
            revNum = revNum * 10 + ld;
            x = x /10;
        }
        return x == revNum || x == revNum / 10;
    }
};