class Solution {
public:
    char shift(char ch , char x) {
        int asci = (int)ch + static_cast<int>(x - '0');
        return char(asci);
    }

    string replaceDigits(string s) {
        int n = s.size();
        for(int i=0;i<n;i++) {
            if(i%2 == 1) {
                s[i] = shift(s[i-1],s[i]);
            }
        }
        return s;
    }
};