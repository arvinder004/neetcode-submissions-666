class Solution {
public:
    bool dfs(vector<vector<char>>& board, vector<vector<bool>>& visited, string word, int idx, int row, int col){
        int m = board.size();
        int n = board[0].size();

        if(idx == word.size()){
            return true;
        }

        if(row<0 || col<0 || row>=m || col>=n || board[row][col] != word[idx] || visited[row][col]){
            return false;
        }

        visited[row][col] = true;

        bool found = 
            dfs(board, visited, word, idx+1, row+1, col) ||
            dfs(board, visited, word, idx+1, row-1, col) ||
            dfs(board, visited, word, idx+1, row, col+1) ||
            dfs(board, visited, word, idx+1, row, col-1);
        
        visited[row][col] = false;

        return found;
    }


    bool exist(vector<vector<char>>& board, string word) {
        int n = board.size();
        int m = board[0].size();
        vector<vector<bool>> visited(n, vector<bool> (m, false));

        for(int i=0; i<n; i++){
            for(int j=0; j<m; j++){
                if(board[i][j] == word[0]){
                    if(dfs(board, visited, word, 0, i, j)){
                        return true;
                    }
                }
            }
        }

        return false;
    }
};
