class Solution {
public:
    bool searchMatrix(vector<vector<int>>& matrix, int target) {
        // run one binary search
        //since the matrix is sorted and each row is also sorted, so treat it as a single sorted array of row * col - 1.

        int rows = matrix.size();
        int cols = matrix[0].size();
        
        int l = 0, r = rows * cols - 1;

        while(l <= r){
            int mid = l + (r-l)/2;

            int row = mid/cols, col = mid%cols;

            if(matrix[row][col] == target){
                return true;
            } else if(matrix[row][col] < target){
                l = mid+1;
            } else {
                r = mid - 1;
            }
        }
        return false;
    }
};
