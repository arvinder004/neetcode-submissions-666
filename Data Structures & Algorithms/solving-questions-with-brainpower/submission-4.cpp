class Solution {
public:

    long long mostPoints(vector<vector<int>>& questions) {
        //bottom up dp
        //we create a dp array all init with 0 and start filling from right to left
        //for each index we fill with the max of take or skip
        //for skip we directly go to the dp[i+1]
        //for take we check if i + brainpower + 1 is in bounds
        // if in bounds we put dp[i] = current + dp[i+brainpower+1] else we put dp[i] = current + 0

        int n = questions.size();
        vector<long long> dp(n+1, 0);

        for(int i=n-1; i>=0; i--){
            long long skip = dp[i+1];
            long long take = questions[i][0];
            if(i + questions[i][1] + 1 < n){
                take += dp[i+questions[i][1] + 1];
            }
            dp[i] = max(skip, take);
        }

        return dp[0];
    }
};
