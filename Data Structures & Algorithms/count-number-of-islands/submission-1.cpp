class Solution {
private:
    void bfs(int row, int col, vector<vector<int>> &vis, vector<vector<char>> &grid){
        //mark starting cell as visited
        vis[row][col] = 1;

        //create a queue to perform dfs
        //each element stores the {row, col} coordinates
        queue<pair<int, int>> q;

        //push the starting cell into the queue
        q.push({row, col});

        int n = grid.size(); //number of rows
        int m = grid[0].size(); //number of columns

        //continue bfs until all connected land cells are visited
        while(!q.empty()){

            //get the front cell from the queue
            int row = q.front().first;
            int col = q.front().second;

            //remove the current cell from the queue
            q.pop();

            //Traverse neighbours
            // for(int delrow=-1; delrow<=1; delrow++){
            //     for(int delcol=-1; delcol<=1; delcol++){
            //         int nrow = row + delrow;
            //         int ncol = col + delcol;

            //         if(nrow>=0 && nrow<n && ncol>=0 && ncol<m && grid[nrow][ncol] == '1' && !vis[nrow][ncol]){
            //             vis[nrow][ncol] = 1;
            //             q.push({nrow, ncol});
            //         }
            //     }
            // }

            //direction arrays to explore 4 neighbouring cells
            int delrow[] = {-1, 0, 1, 0};
            int delcol[] = {0, 1, 0, -1};

            //explore all 4 possible directions
            for(int i=0; i<4; i++){
                //calculate coordinates of the neighbouring cell
                int nrow = row + delrow[i];
                int ncol = col + delcol[i];

                //check whether the neighbour:
                // 1. is withing the grid boundaries
                // 2. contains land ('1)
                // 3. has not already been visited
                if(nrow>=0 && nrow<n && ncol>=0 && ncol<m && grid[nrow][ncol] == '1' && !vis[nrow][ncol]){

                    //mark the neighbour as visited before pushing it to avoid duplicate visits
                    vis[nrow][ncol] = 1;

                    //add the neighbour to the queue, it will be explored in a future iteration
                    q.push({nrow, ncol});
                }
            }
        }
    }

public:
    int numIslands(vector<vector<char>>& grid) {
        int n = grid.size(); //number of rows
        int m = grid[0].size(); // number of cols

        //visited matrix
        vector<vector<int>> vis(n, vector<int>(m, 0));

        //stores count of total number of islands
        int count = 0;

        //traverse every cell in the grid
        for(int row=0; row<n; row++){
            for(int col=0; col<m; col++){

                //if the current cell
                // 1. contains land ('1')
                // 2. has not been visited yet
                // then we have discovered a new island
                if(!vis[row][col] && grid[row][col] == '1'){
                    //increment count
                    count++;

                    //start bfs to visit all land cells connected to this cell. this ensures the entire island is visited and is counted only once
                    bfs(row, col, vis, grid);
                }
            }
        }
        return count;
    }
};
