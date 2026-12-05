class Solution {
public:
    //ADJACENCY LIST
    //each course maps to the list of courses that are its prerequisites
    unordered_map<int, vector<int>> preMap;

    //Stores courses currently beign explored in the DFS path
    //if we encounter a course already in this set, we have found a cycle
    unordered_set<int> visiting;

    bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
        //STEP 1: initialize the adjacency list for every course
        for(int i=0; i<numCourses; i++){
            preMap[i] = {};
        }

        //STEP 2: build the graph
        //prereq[0] = course
        //prereq[1] = prerequisite
        //to complete prereq[0], we must first complete prereq[1]
        for(const auto& prereq: prerequisites){
            preMap[prereq[0]].push_back(prereq[1]);
        }

        //STEP 3: Run DFS from every course
        //we must check every disconnecred component of the graph
        for(int c=0; c<numCourses; c++){

            //if dfs detects a cycle, completing all courses is impossible
            if(!dfs(c)){
                return false;
            }
        }

        //no cyclces found, so all courses can be completed
        return true;
    }

    bool dfs(int crs){
        //if this course is alreay in the current dfs path, we have reached it again, which means there is a cycle
        if(visiting.count(crs)){
            return false;
        }

        //if this course has no prerequisites, it can be completed immmediately
        if(preMap[crs].empty()){
            return true;
        }

        //mark this course as currently being explores
        visiting.insert(crs);

        //explore all prerequisites of the current course
        for(int pre: preMap[crs]){
            //if any prerequisites leads to a cycle, propagate false back to canFinish()
            if(!dfs(pre)){
                return false;
            }
        }

        //all prerequisites have been explores successfully, remove the course from the current DFS path
        visiting.erase(crs);

        //clear its prerequisites. this marks the cuorse as already verified so we do not need to explore it again
        preMap[crs].clear();

        return true;
    }
};
