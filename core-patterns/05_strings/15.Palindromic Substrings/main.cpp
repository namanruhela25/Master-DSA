class Solution {
public:
    string longestPalindrome(string s) {
        int n = s.size();
        if(n == 1) return s;
        int max_len = 1;
        int r,l;
        int start=0;
        for(int i=0;i<n;i++) {
            // odd case
            l = i - 1;
            r = i + 1;
            
            while(r < n && l >= 0 && s[l] == s[r]) {
                if(r - l + 1 > max_len) {
                    max_len = r - l + 1;
                    start = l;
                }
                l--;
                r++;
            }

            // even case
            l = i;
            r = i+1;
            while(r < n && l >= 0 && s[l] == s[r]) {
                if(r - l + 1 > max_len) {
                    max_len = r - l + 1;
                    start = l;
                }
                l--;
                r++;
            }
        }

        return s.substr(start,max_len);
    }
};