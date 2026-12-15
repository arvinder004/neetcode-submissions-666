class Solution {
public:
    vector<int> finalPrices(vector<int>& prices) {
        //instead of searching forward for every item, we can trak indices of items still waiting for a discount in a monotonically increasing stack (ordered by their prices).

        //As we sweep left to right, whenever current price prices[i] is less than or equal to the price at the top index of stack, prices[i] is guaranteed to be the first qualifying discount for that waiting item.

        //popping all such indices from the stack resolves them immediately, and any indices left on the stack at the end receive no discount.

        vector<int> res = prices;
        stack<int> stack;
        for(int i=0; i<prices.size(); i++){
            while(!stack.empty() && prices[stack.top()] >= prices[i]){
                res[stack.top()] -= prices[i];
                stack.pop();
            }
            stack.push(i);
        }

        return res;
    }
};
