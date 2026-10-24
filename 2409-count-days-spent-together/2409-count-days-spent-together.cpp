class Solution {
public:
    int countDaysTogether(string arriveAlice, string leaveAlice, string arriveBob, string leaveBob) {
        int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        int prefix[13] = {0};
        for (int i = 0; i < 12; i++) {
            prefix[i + 1] = prefix[i] + daysInMonth[i];
        }
        auto toDay = [&](const string& s) {
            int month = (s[0] - '0') * 10 + (s[1] - '0');
            int day   = (s[3] - '0') * 10 + (s[4] - '0');
            return prefix[month - 1] + day;
        };
        int start = max(toDay(arriveAlice), toDay(arriveBob));
        int end   = min(toDay(leaveAlice), toDay(leaveBob));
        return max(0, end - start + 1);
    }
};