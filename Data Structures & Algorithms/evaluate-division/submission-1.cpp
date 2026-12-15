class Solution {
public:
    vector<double> calcEquation(vector<vector<string>>& equations, vector<double>& values, vector<vector<string>>& queries) {
        
        //STEP 1: BUILD THE ADJACENCY LIST
        //adj[a] = list of (neighbour b, value of a/b)
        //map a->list of[b, a/b]
        unordered_map<string, vector<pair<string, double>>> adj;
        
        for(int i=0; i<equations.size(); i++){
            string a = equations[i][0]; //numerator
            string b = equations[i][1]; //denominator
            adj[a].emplace_back(b, values[i]); //forward edge: a/b=values[i]
            adj[b].emplace_back(a, 1.0/values[i]); //reverse edge: b/a = 1/values[i]
        }

        //STEP 2: ANSWER EACH QUERY INDEPENDENTLY WITH A BFS
        vector<double> res;
        for(const auto& query: queries){
            string src = query[0]; //we want src / target
            string target = query[1];
            res.push_back(bfs(src, target, adj));
        }

        return res;
    }


    //BFS from src, carrying the product of egde weights so far,
    //when the bfs reaches a node, its weight equals src/node
    //so when we reach target, the weight is src/target, which is the answer
    double bfs(const string& src, const string& target, unordered_map<string, vector<pair<string, double>>>& adj){

        //EDGE CASE
        //a variable that never appeared in any equation is unknown, so the answer is -1.0
        if(!adj.count(src) || !adj.count(target)){
            return -1.0;
        }

        //Queue holds ( current node, src/current node)
        queue<pair<string, double>> q;

        //visited set prevents infinite loops, the graph always has cycles because every edge has a reverse edge
        unordered_set<string> visited;
        
        //start at src. src/src = 1.0
        q.emplace(src, 1.0);
        visited.insert(src); //mark when pushing so a node is never queued twice

        while(!q.empty()){
            auto [node, weight] = q.front();
            q.pop();

            //reached the target: weight is now src/target
            if(node == target){
                return weight;
            }

            //explore every equation that involves 'node'
            //neiWeight = node / nei
            for(const auto& [nei, neiWeight] : adj[node]){
                if(!visited.count(nei)){
                    visited.insert(nei);
                    //chain the ratios
                    //(src/node) * (node/nei) = src/nei
                    q.emplace(nei, weight * neiWeight);
                }
            }
        }

        //the queue emptied without reaching a target, so source and target are in different connected component, their ratio cant be determined: return -1.0
        return -1.0;
    }
};