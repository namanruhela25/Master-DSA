class Solution {
public:
    string frequencySort(string s) {
        map<char,int> mp;
        string ans="";
        for(auto &el : s) {
            mp[el]++;
        }
        multimap<int,char,greater<int>> myMp;
        for(auto &el : mp) {
            myMp.insert({el.second,el.first});
        }

        for(auto &el : myMp) {
            ans+=string(el.first,el.second);
        }

        return ans;
    }
};