class Solution {
public:
    vector<vector<int>> result;

    void solve(int index, int remainingTarget, vector<int>& candidates, vector<int>& current){
        //base case, if remaining target becomes 0, we have found a valid combination
        if(remainingTarget == 0){
            result.push_back(current);
            return;
        }

        //explore all possible candidates starting from index
        for(int i=index; i<candidates.size(); i++){

            //skip duplicates at the same recursion level to avoid generating duplicate combinations
            if(i > index && candidates[i] == candidates[i-1]){
                continue;
            }

            //since the array is sorted, no further candidate can produce a valid combination if this exceeds the target.
            if(candidates[i] > remainingTarget){
                break;
            }

            //TAKE: include the current candidate
            current.push_back(candidates[i]);

            //move to i+1 because each element can be used at most once in a combination
            solve(i+1, remainingTarget - candidates[i], candidates, current);


            //BACKTRACK: remove teh chose candidate before exploring the next possibility
            current.pop_back();
        }
    }

    vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
        //clear previous results.
        result.clear();

        //sort candidates to bring duplicate values together and enable duplicate skipping and early termination
        sort(candidates.begin(), candidates.end());
        
        //stores the current combination
        vector<int> current;

        //start recursion from index 0 with the full target
        solve(0, target, candidates, current);

        return result;
    }
};
