class Solution {
public:
    vector<vector<int>> dp;
    int solve(int index, int prevIndex, vector<int>& nums){
        //base case
        if(index == nums.size()){
            return 0;
        }

        if(dp[index][prevIndex+1] != -1){
            return dp[index][prevIndex+1];
        }

        //option 1: skip current element
        int skip = solve(index+1, prevIndex, nums);

        //option 2: take current element
        int take = 0;

        if(prevIndex == -1 || nums[index] > nums[prevIndex]){
            take = 1 + solve(index+1, index, nums);
        }

        return dp[index][prevIndex+1] = max(take, skip);
    }

    int lengthOfLIS(vector<int>& nums) {
        dp.resize(nums.size(), vector<int>(nums.size()+1, -1));
        return solve(0, -1, nums);
    }
};
