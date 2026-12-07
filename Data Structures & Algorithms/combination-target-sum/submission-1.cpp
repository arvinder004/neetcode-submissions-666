class Solution {
public:
    //use backtracking, explore all possible combinations.
    //at every index: 
    //----take: include the current number in our combination and reduce the remaining target. we recursively call the same index because we are allowed to reuse the same number unlimited times.
    ///----skip: dont include the current number and move to the next index to explore other candidates

    vector<vector<int>> result;

    void solve(int index, int remainingTarget, vector<int>& nums, vector<int>& current){
        //base case 1
        //if remaining target becomes 0, we have found a valid combination whose sum equals the target
        if(remainingTarget == 0){
            result.push_back(current);
            return;
        }

        //base case 2
        //if remaining target becomes negative, we have exceeded the target, so this path is invalid
        //if index reaches nums.size(), there are no more candidates left to explore
        if(remainingTarget < 0 || index == nums.size()){
            return;
        }


        // take choice
        //include the nums[index] in our current combination
        current.push_back(nums[index]);

        //reduce remaining target by the chosen number, we pass the same index because each number can be picked unlimited times.
        solve(index, remainingTarget-nums[index], nums, current);
        
        //backtracking
        //remove the previously selected element
        current.pop_back();

        //skip choice
        //move to next index without choosing the current element
        solve(index+1, remainingTarget, nums, current);
    }

    vector<vector<int>> combinationSum(vector<int>& nums, int target) {
        result.clear();

        //current stores combination currently being explored
        vector<int> current;

        //recursion starts from index 0 with the full target
        solve(0, target, nums, current);

        return result;
    }
};
