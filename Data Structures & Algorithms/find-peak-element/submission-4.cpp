class Solution {
public:
    //BINARY SEARCH
    //if(nums[mid] < nums[mid+1]) the array is increasing towards the right, there must be a peak on the right
    //if(nums[mid] > nums[mid+1]) there must be a peak on the left
    int findPeakElement(vector<int>& nums) {
        int l = 0, r = nums.size() - 1;

        while(l < r){
            int mid = l + (r-l)/2;

            if(nums[mid] < nums[mid+1]){
                //there is a peak on the right
                l = mid+1;
            } else {
                //there is a peak on the left
                r = mid;
            }
        }
        //when l == r, we have narrowed the search to a peak
        return l;
    }
};