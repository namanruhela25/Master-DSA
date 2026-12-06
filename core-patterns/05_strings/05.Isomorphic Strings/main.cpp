class Solution {
public:
    bool isIsomorphic(string s, string t) {
        int n = s.size(), m = t.size();
        if(n != m) return false;
        int i=0;
        vector<int> SVal(200,-1);
        vector<int> TVal(200,-1);
        while(i<n) {
            if(SVal[s[i]]!=TVal[t[i]]) return false;

            SVal[s[i]] = i;
            TVal[t[i]] = i;
            i++;
        }
        return true;
    }
};