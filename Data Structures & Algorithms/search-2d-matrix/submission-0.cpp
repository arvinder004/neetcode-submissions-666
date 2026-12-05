class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        //BINARY SEARCH
        //set top = 0, bot = ROWS - 1

        int rows = matrix.size();
        int cols = matrix[0].size();

        int top = 0, bottom = rows-1;

        //binary search over the rows
        while(top <= bottom){
            int row = (top + bottom)/2;

            //if target is greater than the last element of this row -> move down (top = row + 1)
            if(matrix[row][cols-1] < target){
                top = row + 1;
            } else if(matrix[row][0] > target){
                //if target is smaller than the first element -> move up (bot = row - 1)
                bottom = row - 1;
            } else {
                //otherwise target must be in this row
                break;
            }
        }

        //now binary search the found row
        if(!(top <= bottom)){
            return false;
        }

        int row = (top + bottom) / 2;
        int l =0, r = cols-1;
        while(l<=r){
            int m = (l+r)/2;
            if(target > matrix[row][m]){
                l = m + 1;
            } else if(target < matrix[row][m]){
                r = m - 1;
            } else {
                return true;
            }
        }
        return false;
    }
};
