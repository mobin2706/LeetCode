class Solution {
public:
    vector<int> arrayChange(vector<int>& nums, vector<vector<int>>& operations) {
        int n=nums.size();
        unordered_map<int,int> mp;
        for(int i=0;i<n;i++){
            mp[nums[i]]=i;
        }
        int m=operations.size();
        for(int i=0;i<m;i++){
            auto it=operations[i];
            int ind=mp[it[0]];
            nums[ind]=it[1];
            // update hashmap
            mp.erase(it[0]);
            mp[it[1]]=ind;
        }
        return nums;
    }
};