class Solution {
public:
// we will first create a vector to store the visited nodes (false not visited, true visited)

// then we will create a adjacency list using the edges that are given to us.

// using dfs we will explore each of them until we keep on finding any neighbor.

// then we will have one connected component.

// after that we need to check if there are any other nodes as unvisited. if present we will again run dfs through them and increment the count of the connected components.

// we repeat this until there are no unvisited nodes

    void dfs(int node, vector<vector<int>> &adj, vector<bool> &visited){
        //mark current node as visited
        visited[node] = true;

        //explore all neighbors
        for(int neighbor: adj[node]){
            //visit only unvisited neighbors
            if(!visited[neighbor]){
                dfs(neighbor, adj, visited);
            }
        }
    }

    int countComponents(int n, vector<vector<int>>& edges) {
        vector<bool> visited(n, false);

        vector<vector<int>> adj(n);

        for(auto edge: edges){
            adj[edge[0]].push_back(edge[1]);
            adj[edge[1]].push_back(edge[0]);
        }

        int count = 0;

        for(int i=0; i<n; i++){
            //if a neighbor is not visited, recursively call dfs
            if(!visited[i]){
                count++;
                dfs(i, adj, visited);
            }
        }

        return count;
    }
};
