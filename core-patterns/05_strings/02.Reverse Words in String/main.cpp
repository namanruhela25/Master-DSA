class Solution {
public:
    string reverseWords(string s) {
        int i = 0;
        int j = 0;
        int n = s.size();
        string temp = "",ans = "";

        while(j<n) {
            if(s[j] == ' ' && i == j) {
                i++;
                j++;
            } else if(s[j] != ' ') {
                temp = temp + s[j];
                j++;
            } else {
                if(ans == "") ans = temp;
                else ans = temp + " " + ans;
                i = j;
                temp = "";
            }
        }

        if(temp != "") {
            if(ans == "") ans = temp;
            else ans = temp + " " + ans;
        }

        return ans;
    }
};