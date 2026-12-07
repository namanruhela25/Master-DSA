class Solution {
public:
    int subarraysWithKDistinct(vector<int>& nums, int k) {
        int n = nums.size();
        int i =0, j=0;
        int i_valid = 0;
        
        int result = 0;
        unordered_map<int,int> mp;

        while(j < n) {
            mp[nums[j]]++;
            
            // Handle greater case;
            while(mp.size() > k) {
                mp[nums[i]]--;
                if(mp[nums[i]] == 0) {
                    mp.erase(nums[i]);
                }
                i++;
                i_valid = i;
            }

            // Handle : take only smallest valid subarray i.e decrease frequency keep only minimal elements
            // i should move because that will exact valid window j is already ahead of i, and based on this 
            // we decide i_valid and number of substrings
            while(mp[nums[i]] > 1) {
                mp[nums[i]]--;
                i++;
            }
            if(mp.size() == k)
                result = result + (1 + (i - i_valid));
            j++;
        }
        return result;
    }
};