class Solution {
public:
    // 1. build the adjacency list
    // 2. find a topological ordering
    // 3. cycles -> returns an empty array
    // 4. topological sort
        // calculate indegree of every course
        //courses with indegree 0 can be taken immediately
        //add them to a queue
        //process each course and reduce the indegree of neighbors(dependent courses)
        //whenever a course's indegree becomes 0, add it to the queue
        //if the final ordering contains all numCourses, return it, otherwise return {}
    vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {

        //STEP 1: Build the adjacency list
        //for every pair[a,b], we need to complete b before a
        //b -> a
        vector<vector<int>> adj(numCourses);
        for(auto &prerequisite: prerequisites){
            int a = prerequisite[0];
            int b = prerequisite[1];

            adj[b].push_back(a);
        }

        //STEP 2: Calculate the indegree of every course
        //indegree[i] = number of prerequisites course i has
        //a course with 0 indegree has no pending prerequisites and can be taken immediately
        vector<int> indegree(numCourses, 0);
        for(int i=0; i<numCourses; i++){
            for(int neighbor: adj[i]){
                indegree[neighbor]++;
            }
        }

        //STEP 3: Add all courses with indegree 0 to the queue
        //these courses can be completed immediately because they dont depend on any other courses
        queue<int> q;
        for(int i=0; i<numCourses; i++){
            if(indegree[i] == 0){
                q.push(i);
            }
        }

        //stores the topological ordering of courss
        vector<int> order;

        //STEP 4: Perform BFS using kahn's algorithm
        while(!q.empty()){
            //take a course whose prerequisite is complete
            int course = q.front();
            q.pop();

            //add this course to final ordering
            order.push_back(course);

            //process all courses that depend of the current course
            for(int neighbor: adj[course]){
                //we have now completed 1 prerequisite for neighboring course
                indegree[neighbor]--;

                //if no prerequisite remain, this course is available to take
                if(indegree[neighbor] == 0){
                    q.push(neighbor);
                }
            }
        }

        //STEP 5: Detect whether a cycle exists
        //if we successfully process every course, a valid topological ordering exists
        //if some courses remain unprocessed they are involved in a cycle
        if(order.size() != numCourses){
            return {};
        }
        return order;
        
    }
};
