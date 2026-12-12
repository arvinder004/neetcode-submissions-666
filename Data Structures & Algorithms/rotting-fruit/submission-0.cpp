class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        //initialize a queue to store position of rotten oranges
        queue<pair<int, int>> q;

        //fresh denotes count, and time denotes number of minutes
        int fresh = 0;
        int time = 0;

        //loop to store positions of rotten oranges and count of fresh oranges
        for(int r=0; r<grid.size(); r++){
            for(int c=0; c<grid[0].size(); c++){
                //fresh orange
                if(grid[r][c] == 1){
                    fresh++;
                }

                //rotten orange
                if(grid[r][c] == 2){
                    q.push({r, c});
                }
            }
        }

        //vectors to store directions
        vector<pair<int, int>> directions = {{0,1}, {0,-1}, {1,0}, {-1, 0}};

        //while queue is not empty and count of fresh is greater than 0
        while(fresh>0 && !q.empty()){
            int length = q.size();
            for(int i=0; i<length; i++){
                auto curr = q.front();
                q.pop();
                int r = curr.first;
                int c = curr.second;

                for(const auto& dir: directions){
                    int row = r + dir.first;
                    int col = c + dir.second;
                    //if row and col are in bounds and current cell is not empty, update it to rotten (2)
                    if(
                        row >= 0 && row < grid.size() && 
                        col >= 0 && col < grid[0].size() &&
                        grid[row][col] == 1
                    ){
                        grid[row][col] = 2;
                        q.push({row, col});
                        fresh--;
                    }
                }
            }
            time++;
        }
        return fresh == 0 ? time : -1;
    }
};
