class Solution {
public:
    int sumOfSquares(int n){
        int output = 0;
        while(n>0){
            int rem = n%10;
            output += (rem * rem);
            n /= 10;
        }
        return output;
    }    

    bool isHappy(int n) {
        // FIRST APPROACH - HASH SET

        // unordered_set<int> visited;
        
        // //while n is not visited -> replace n with square of its digits 
        // //if n becomes 1 return true
        // while(visited.find(n) == visited.end()){
        //     visited.insert(n);
        //     n = sumOfSquares(n);
        //     if(n == 1) return true;
        // }

        // //we exit the loop only when n is repeated and hence return false
        // return false;


        //SECOND APPROACH - FAST AND SLOW POINTERS - I
        
        //treat the transformation n->sumOfSquares(n) as a linked list.
        //use 2 pointers slow (one step at a time) and fast (2 steps at a time)
        // if there is a cycle fast and slow will eventually meet
        if(n == 1) return true;
        
        int slow = n;
        int fast = sumOfSquares(n);

        while(slow != fast){
            slow = sumOfSquares(slow);
            fast = sumOfSquares(sumOfSquares(fast));
            if(fast == 1) return true;
        }

        return false;
    }
};
