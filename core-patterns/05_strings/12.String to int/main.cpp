class Solution {
public:
    int myAtoi(string s) {
        int i=0;
        int n = s.size();
        long ans = 0;
        int sign = 1;

        while(s[i] == ' ' && i<n) {
            i++;
        }

        if(s[i] == '-') {
            sign = -1;
            i++;
        } else if(s[i] == '+') {
            i++;
        }

        while(i < n && isdigit(s[i])) {
            ans = ans * 10 + (s[i] - '0');
            if(ans * sign >= INT_MAX) return INT_MAX;
            if(ans * sign <= INT_MIN) return INT_MIN;
            i++;
        }

        return (int)ans * sign;
    }
};