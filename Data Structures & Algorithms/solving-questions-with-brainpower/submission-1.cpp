class Solution {
public:
    vector<long long>dp;

    long long solve(int index, vector<vector<int>>& questions){
        //base case
        //if index is beyond the array, the exam ends
        if(index >= questions.size()){
            return -0;
        }

        if(dp[index] != -1){
            return dp[index];
        }

        //we take the current question and move to the next index = index + brainpower+1
        long long take = questions[index][0] + solve(index + questions[index][1] + 1, questions);

        //we skip the current question and move directly to the next question
        long long skip = solve(index+1, questions);

        //we return the maximum points
        return dp[index] = max(take, skip);
    }

    long long mostPoints(vector<vector<int>>& questions) {
        dp.assign(questions.size(), -1);

        //we start the recursion from 0 index
        return solve(0, questions);
    }
};
