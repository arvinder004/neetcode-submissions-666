class Solution {
public:
    vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
        //build a hash map that maps each element in nums1 to its index
        unordered_map<int, int> nums1Idx;
        for(int i=0; i<nums1.size(); i++){
            nums1Idx[nums1[i]] = i;
        }

        //initalize result array with all -1 values
        vector<int> res(nums1.size(), -1);

        //iterate through num2 with a stack
        stack<int> stk;

        for(int num: nums2){
        //while the stack is not empty and the current element is greater than the stack
            while(!stk.empty() && num > stk.top()){
                //pop the top, find its index in nums1, and set result[index] to current element
                int val = stk.top();
                stk.pop();
                int idx = nums1Idx[val];
                res[idx] = num;
            }

            //if current element is in nums1. push it to the stack
            if(nums1Idx.find(num) != nums1Idx.end()){
                stk.push(num);
            }
        }
        return res;
        
    }
};