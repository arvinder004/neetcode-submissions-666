class Solution {
public:
    bool canEatAll(int mid, vector<int>& piles, int h){
        long long actualHours = 0;

        for(int &x: piles){
            actualHours += x/mid;

            if(x%mid != 0){
                actualHours++;
            }
        }

        return actualHours<=h;
    }

    int minEatingSpeed(vector<int>& piles, int h) {
        int n = piles.size();

        int l = 1; 
        int r = *max_element(piles.begin(), piles.end());

        while(l <= r){
            int mid = l + (r-l)/2;

            if(canEatAll(mid, piles, h)){
                r = mid-1;
            } else {
                l = mid+1;
            }
        }
        return l;
    }
};
