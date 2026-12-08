class Solution {
public:
    //memoization table to store the number of unique paths from each cell(row, col) to the destination
    vector<vector<int>> dp;


    int solve(int row, int col, int m, int n){
        int totalPaths=0;

        //base case 1: if we move outside the grid boundaries, this is not a valid path
        if(row>=m || col>=n){
            return 0;
        }

        //base case 2: if we reach the bottom-right cell(Destination), we have found one valid path
        if(row == m-1 && col == n-1){
            return 1;
        }

        // if we have already calcualted the number of paths from this cell, return the stored result
        if(dp[row][col] != -1){
            return dp[row][col];
        }

        //option 1: move down to the next row
        int down = solve(row+1, col, m, n);

        //option 2: move right to the next col
        int right = solve(row, col+1, m, n);

        //total paths from the current cell = paths obtained by moving down + paths obtained by moving right
        //store the result in the memoization table
        return dp[row][col] = down + right;
        
    }

    int uniquePaths(int m, int n) {
        //initialize the dp table with -1.
        //-1 indicates that a particular cell's result has not been calculated yet
        dp.resize(m, vector<int>(n, -1));

        //start exploring from top-left corner(0,0)
        return solve(0, 0, m, n);
    }
};
