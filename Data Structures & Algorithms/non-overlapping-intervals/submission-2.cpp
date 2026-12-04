class Solution {
public:
    int eraseOverlapIntervals(vector<vector<int>>& intervals) {
        sort(intervals.begin(), intervals.end(), [](auto &a, auto&b){
            return a[1] < b[1];
        });
        int res = 0, prevEnd = intervals[0][1];

        for(int i=1; i<intervals.size(); i++){
            int start = intervals[i][0];
            int end = intervals[i][1];

            //overlap
            if(start < prevEnd){
                res++;
            } else {
                //no overlap
                prevEnd = end;
            }
        }
        return res;
    }
};
