class Solution {
public:
    bool isAnagram(string s, string t) {
        if(s.size()!=t.size()) return false;
        vector<int> count(26,0);
        for(auto &el : s) {
            count[el - 'a']++;
        }
        for(auto &el : t) {
            if(count[el - 'a'] == 0) return false;
            count[el-'a']--;
        }
        return true;
    }
};