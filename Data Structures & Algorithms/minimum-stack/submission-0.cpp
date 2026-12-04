class MinStack {
public:
    MinStack() {
        
    }
    
    stack<pair<int, int>> st;

    void push(int val) {
        //push will be same as the push in stack but we will push a pair (element, minSoFar), keeping the minimum element seen so far. so in future if a current minimum is asked we can return stack.top().second
        
        //if the stack is empty the current element is the minimum
        if(st.empty()){
            st.push({val, val});
        } else {
            //otherwise compare the new element with the previous minimum
            int minSoFar = min(val, st.top().second);
            st.push({val, minSoFar});
        }
    }
    
    void pop() {
        //simply remove the top pair
        st.pop();
    }
    
    int top() {
        //return the value of element from the top pair
        return st.top().first;
        
    }
    
    int getMin() {
        //return the value of minSoFar from the top pair
        return st.top().second;
    }
};
