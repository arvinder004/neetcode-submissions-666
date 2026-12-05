class Solution {
public:
    vector<int> dailyTemperatures(vector<int>& temperatures) {
        // STACK SOLUTION
        //as we scan forward, whenever we find a temperature higher than the one on the top of the stack it means we have just discovered the "next warmer day" for that earlier day.
        //we pop it, compute the difference in days and continue

        //initialize stack and result vector
        //we will store <val, index> in the stack to compute the difference between the days
        vector<int> res(temperatures.size(), 0);
        stack<pair<int, int>> stk;

        //iterate through the temperature vector
        for(int i=0; i<temperatures.size(); i++){
            int t = temperatures[i];

            //if the stack is not empty and the t is greater than top of the stack we have found the "next greater temperature" for the element in the top of the stack.
            //so we will compute the days by index_of_t (i) - index_of_top_of_the_stack
            while(!stk.empty() && stk.top().first < t){
                pair gt_ind = stk.top();
                stk.pop();
                res[gt_ind.second] = i - gt_ind.second;
            }

            //in case when stack is empty and all case we push the current element in temperatures to the stack with the index
            stk.push({t, i});
        }
        return res;
    }
};
