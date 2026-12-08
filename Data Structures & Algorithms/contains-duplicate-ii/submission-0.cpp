class Solution {
public:
    bool containsNearbyDuplicate(vector<int>& nums, int k) {
        //hashmap stores the more recent index of each number
        unordered_map<int, int> mp;

        //traverse the array
        for(int i=0; i<nums.size(); i++){
            //check if current number already exists in the map
            if(mp.find(nums[i]) != mp.end()){
                //calculate distance between the current index and the previously found
                if(i - mp[nums[i]] <= k){
                    return true;
                }

                //previous occurrence is too far away
                //update to the current index
                mp[nums[i]] = i;
            } else {
                //number encountered for the first time, store its value and current index
                mp[nums[i]] = i;
            }
        }

        //no duplicate found
        return false;
    }
};