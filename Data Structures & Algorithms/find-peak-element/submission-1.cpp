class Solution {
public:
    int findPeakElement(vector<int>& nums) {
        int n = nums.size();
        for(int i=0; i<n; i++){
            //check whether the left neighbor is smaller
            bool left = (i==0 || nums[i] > nums[i-1]);

            //check whether the right neighbor is smaller
            bool right = (i == n-1 || nums[i] > nums[i+1]);

            if(left && right){
                return i;
            }
        }
        return -1;
    }
};