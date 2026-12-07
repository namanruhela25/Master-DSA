class Solution {
public:
    int countMax(vector<int> &freq) {
        int max_val = INT_MIN;
        for(int i=0;i<freq.size();i++) {
            if(freq[i]!=0)
                max_val = max(max_val,freq[i]);
        }
        return max_val;
    }

    int countMin(vector<int> &freq) {
        int min_val = INT_MAX;
        for(int i=0;i<freq.size();i++) {
            if(freq[i]!=0)
                min_val = min(min_val,freq[i]);
        }
        return min_val;
    }

    int beautySum(string s) {
        int n = s.size();
        int sum = 0;

        for(int i=0;i<n;i++) {
            vector<int> freq(26,0);
            for(int j=i;j<n;j++) {
                freq[s[j] - 'a']++;
                int result = countMax(freq) - countMin(freq);   
                sum = sum + result;
            }
        }
        return sum;
    }
};