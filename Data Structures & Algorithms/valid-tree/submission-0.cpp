class Solution {
public:
    // if a neighbor is parent -> ignore it
    // if a neighbor is already visited and NOT the parent -> you have found a cycle
    // if a neighbot is not a patent and not visited -> explore it
    // if DFS finishes but some nodes remain unvisited, the graph is disconnected -> NOT a tree

    //CONDITIONS FOR A VALID TREE:
    // no cycles - the graph must not contain a cycle
    // connected - every node must be reachable from the starting node

    bool dfs(int node, int parent, vector<bool> &visited, vector<vector<int>>& adj){

        visited[node] = true;

        for(int neighbor: adj[node]){
            //exclude the parent
            if(neighbor == parent){
                continue;
            }

            //cycle detected -> if neighbor is already visited and is not a parent
            if(visited[neighbor]){
                return false;
            }

            //if neighbor is not visited, recursively explore every unvisited neighbor
            if(!dfs(neighbor, node, visited, adj)){
                return false;
            }
        }
        return true;
    }

    bool validTree(int n, vector<vector<int>>& edges) {
        //initially no node has been visited
        vector<bool> visited(n, false);

        //create an adjacency list with n empty vectors
        vector<vector<int>> adj(n);

        //build the undirected graph
        for(auto edge: edges){
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        //start dfs from node 0
        //-1 means node 0 has no parent
        if(!(dfs(0, -1, visited, adj))){
            return false;
        }

        //check whether every node was visited
        //if not the graph is disconnected
        for(int i=0; i<n; i++){
            if(!visited[i]){
                return false;
            }
        }

        //connected graph with no cycles = valid tree
        return true;
    }
};
