class Solution {
public:
    bool canEatAll(int mid, vector<int>& piles, int h){
        // Stores the total number of hours required to finish eating all the piles.
        long long actualHours = 0;

        for(int &x: piles){
            // Calculate the hours needed to eat this pile.
            // Integer division gives the number of complete hours.
            actualHours += x/mid;

            // If some bananas are left after integer division,
            // Koko needs one additional hour to finish this pile.
            if(x%mid != 0){
                actualHours++;
            }
        }

        return actualHours<=h;
    }

    int minEatingSpeed(vector<int>& piles, int h) {
        int n = piles.size();

        // Minimum possible eating speed is 1 banana per hour.
        int l = 1; 

        //maximum possible eating speed is the largest pile
        //at this speed, koko can finish each pile in at most one hour
        int r = *max_element(piles.begin(), piles.end());

        //binary search on the answer
        while(l <= r){
            int mid = l + (r-l)/2;

            if(canEatAll(mid, piles, h)){
                //current speed is sufficient.
                //try a smaller speed to find the minimum feasible answer
                r = mid-1;
            } else {
                //current speed is too slow
                //increase the minimum possible reding speed
                l = mid+1;
            }
        }
        //l represents the smallest eating speed that allows koko to eat ll bananana
        return l;
    }
};
