class Solution {
public:
    vector<vector<int>> insert(vector<vector<int>>& intervals, vector<int>& newInterval) {

        vector<vector<int>> result;

        //initialize the new intervals
        int newStart = newInterval[0];
        int newEnd = newInterval[1];

        int i=0;
        int n = intervals.size();

        //phase 1: add all intervals completely before newInterval
        while(i < n && intervals[i][1] < newStart){
            result.push_back(intervals[i]);
            i++;
        }

        //phase 2: merge all overlapping intervals
        while(i<n && intervals[i][0] <= newEnd){
            newStart = min(newStart, intervals[i][0]);
            newEnd = max(newEnd, intervals[i][1]);
            i++;
        }

        //phase3: add the merged interval exactly once
        result.push_back({newStart, newEnd});

        //phase4: add all the remaining intervals
        while(i < n){
            result.push_back(intervals[i]);
            i++;
        }

        return result;   
    }
};
