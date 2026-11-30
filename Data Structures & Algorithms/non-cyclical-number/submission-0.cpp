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
        unordered_set<int> visited;
        
        //while n is not visited -> replace n with square of its digits 
        //if n becomes 1 return true
        while(visited.find(n) == visited.end()){
            visited.insert(n);
            n = sumOfSquares(n);
            if(n == 1) return true;
        }

        //we exit the loop only when n is repeated and hence return false
        return false;
    }
};
