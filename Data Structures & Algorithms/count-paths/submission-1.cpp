class Solution {
public:
    vector<vector<int>> dp;
    int solve(int row, int col, int m, int n){
        int totalPaths=0;

        if(row>=m || col>=n){
            return 0;
        }

        if(row == m-1 && col == n-1){
            return 1;
        }

        if(dp[row][col] != -1){
            return dp[row][col];
        }

        return dp[row][col] = solve(row+1, col, m, n) + solve(row, col+1, m, n);
        
    }

    int uniquePaths(int m, int n) {
        dp.resize(m, vector<int>(n, -1));
        return solve(0, 0, m, n);
    }
};
