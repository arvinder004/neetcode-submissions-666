class Solution {
public:
    vector<vector<int>> result;

    void solve(int index, int remainingTarget, vector<int>& nums, vector<int>& current){
        //base case
        if(remainingTarget == 0){
            result.push_back(current);
            return;
        }

        if(remainingTarget < 0 || index == nums.size()){
            return;
        }


        // take choice
        current.push_back(nums[index]);
        solve(index, remainingTarget-nums[index], nums, current);
        
        //backtracking
        current.pop_back();

        //skip choice
        solve(index+1, remainingTarget, nums, current);
    }

    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        result.clear();
        vector<int> current;

        //recursion
        solve(0, target, nums, current);

        return result;
    }
};
