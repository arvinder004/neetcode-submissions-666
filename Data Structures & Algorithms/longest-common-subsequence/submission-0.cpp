class Solution {
public:
    vector<vector<int>> dp;
    int LCS(int i, int j, string text1, string text2){

        //base case when either of the strings end
        if(i == text1.size() || j == text2.size()){
            return 0;
        }

        if(dp[i][j] != -1){
            return dp[i][j];
        }

        //character match
        if(text1[i] == text2[j]){
            return dp[i][j] =  1 + LCS(i+1, j+1, text1, text2);
        }
            return dp[i][j] = max(LCS(i+1, j, text1, text2), LCS(i, j+1, text1, text2));
        

    }

    int longestCommonSubsequence(string text1, string text2) {
        dp.resize(text1.size(), vector<int>(text2.size(), -1));
        return LCS(0, 0, text1, text2);
    }
};
