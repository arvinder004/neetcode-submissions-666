class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int rightProduct = 1, leftProduct = 1;
        int res = nums[0];
        int n = nums.size();

        for(int i=0; i<n; i++){

            //if product is zero change it to 1
            rightProduct = rightProduct == 0 ? 1 : rightProduct;
            leftProduct = leftProduct == 0 ? 1 : leftProduct;

            rightProduct *= nums[i];
            leftProduct *= nums[n-i-1];

            res = max(res, max(rightProduct, leftProduct));
        }

        return res;
    }
};
