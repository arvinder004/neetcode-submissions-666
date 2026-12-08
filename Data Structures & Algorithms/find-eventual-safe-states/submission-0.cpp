class Solution {
public:
    //A NODE IS SAFE IF:
        //it has no outgoing edges
    //A NODE IS UNSAFE IS:
        //it can reach a cycle, even if it also has another path leading to a terminal node

    //dfs: if we encounter the node in the dfs part of that node, then we stop and return false for that node.
    //also a node is safe if all its neighbors are safe

    //0 - not visited, 1 - currently being visited, 2 - confirmed safe
    vector<int> visited;

    bool dfs(int node, vector<vector<int>>& graph){
        //if this node is already in current dfs path we have executed a cycle
        if(visited[node] == 1){
            return false;
        }

        //mark this node as currentlt being visited
        visited[node] = 1;

        //explore every outgoing neighbor
        for(int neighbor: graph[node]){
            //if even one neighbor is unsafe the current node is also unsafe
            if(!dfs(neighbor, graph)){
                return false;
            }
        }
        //all neighbors are safe
            visited[node] = 2;
            return true;
    }

    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        visited.resize(n, 0);

        vector<int> res;

        //check every node
        for(int i=0; i<n; i++){

            //include only nodes confirmed ot be sfe
            if (dfs(i, graph)){
                res.push_back(i);
            }
        }

        return res;
    }
};
