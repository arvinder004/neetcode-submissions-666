class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        // intuition -> check for every row, col, and 3x3 sub box. store the numbers in a vector. Return false if any of the number's frequency goes more than 1. otherwise return true at the end

        vector<vector<int>> rows(9, vector<int>(10, 0)); //frequency of num in row i;
        vector<vector<int>> cols(9, vector<int>(10, 0)); //frequency of num in col i
        vector<vector<int>> boxes(9, vector<int>(10, 0)); // frequency of num in box k

        //TO IDENTIFY THE BOX: 
        // boxIndex = (i/3)*3 + (j/3);
        // boxIndex means the box in which the cell [i][j] is part of

        for(int i=0; i<9; i++){
            for(int j=0; j<9; j++){
                if(board[i][j] == '.'){
                    continue;
                }

                //extracting the numbe from string stored in the cell
                int num = board[i][j] - '0';

                //extracting the number of box
                int boxIndex = (i/3) * 3 + (j/3);

                //checking if any of the frequency is already greater than 0
                if(rows[i][num] > 0 || cols[j][num] > 0 || boxes[boxIndex][num] > 0){
                    return false;
                }

                //increasing the frequency
                rows[i][num]++;
                cols[j][num]++;
                boxes[boxIndex][num]++;
            }
        }
        return true;
    }
};
