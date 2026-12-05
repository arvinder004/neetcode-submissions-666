class Solution {
public:
    double findMedianSortedArrays(vector<int>& nums1, vector<int>& nums2) {
        int size = nums1.size() + nums2.size();

        int i = 0, j = 0, prev = 0, curr = 0;

        for(int k = 0; k<=size/2; k++){
            //first put the value of curr to prev
            prev = curr;

            // both arrays have elements
            if(i < nums1.size() && j < nums2.size()){
                //compare elements and take the smaller
                if(nums1[i] < nums2[j]){
                    curr = nums1[i];
                    i++;
                } else {
                    curr = nums2[j];
                    j++;
                }

            } else if(i < nums1.size()){ // only nums1 has elements left
                curr = nums1[i];
                i++;
            } else{ // only nums2 has elements left
                curr = nums2[j];
                j++;
            }
        }

        //calculate the median
        if(size % 2 == 0){
            return (curr + prev)/2.0;
        } else {
            return curr;
        }
        
    }
};
