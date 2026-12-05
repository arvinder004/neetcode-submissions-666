class Solution {
public:
    vector<vector<int>> pacific;
    vector<vector<int>> atlantic;

    void dfs(vector<vector<int>> &heights, vector<vector<int>> &vis, int row, int col){
        int m = heights.size();
        int n = heights[0].size();

        if(row<0 || row>=m || col<0 || col>=n || vis[row][col]){
            return;
        }

        vis[row][col] = 1;


        int xdist[] = {-1,0,1,0};
        int ydist[] = {0,1,0,-1};

        for(int i=0; i<4; i++){
            int nrow = row + xdist[i];
            int ncol = col + ydist[i];

            if(nrow>=0 && nrow<m && ncol>=0 && ncol<n && vis[nrow][ncol] != 1 && heights[nrow][ncol] >= heights[row][col]){
                dfs(heights, vis, nrow, ncol);
            }
            
        }
    }

    vector<vector<int>> pacificAtlantic(vector<vector<int>>& heights) {
        int m = heights.size();
        int n = heights[0].size();

        pacific.resize(m, vector<int>(n, 0));
        atlantic.resize(m, vector<int>(n, 0));

        //pacific
        //top and left
        //[0][i] -> i=0 to m-1
        //[j][0] -> j=0 to n-1


        //atlantic
        //bottom and right
        //[n-1][i] -> i=0 to m-1
        //[j][m-1] -> j=0 to n-1

        for(int i=0; i<m; i++){
            //pacific: left col
            dfs(heights, pacific, i, 0);

            //atlantic: right col
            dfs(heights, atlantic, i, n-1);
        }

        for(int j=0; j<n; j++){
            //pacific: top row
            dfs(heights, pacific, 0, j);

            //atlantic: bottom row
            dfs(heights, atlantic, m-1, j);

        }
        
        vector<vector<int>> result;
        for(int i=0; i<m; i++){
            for(int j=0; j<n; j++){
                if(atlantic[i][j] == 1 && pacific[i][j] == 1){
                    result.push_back({i, j});
                }
            }
        }
        return result;
    }
};
