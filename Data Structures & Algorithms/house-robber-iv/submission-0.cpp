class Solution {
public:
    int minCapability(vector<int>& nums, int k) {
        //search space
        int low = *min_element(nums.begin(), nums.end());
        int high = *max_element(nums.begin(), nums.end());

        //binary search
        while(low < high){
            int mid = low + (high - low)/2;
            int count = 0; //houses robbed with capability = mid

            //greedy check - can we rob >= k non-adjacent houses, each <= mid
            for(int i=0; i<nums.size(); i++){
                if(nums[i] <= mid){
                    //this house is affordable
                    count++;
                    i++; //skip the next house
                }
            }

            if(count >= k){
                high = mid; //mid works, keep it, look for something smaller
            } else {
                low = mid + 1; // mid fails, the answer must be larger
            }
        }
         
        //low == high, the smallest capability works
        return low;
    }
};
