/*
// Definition for a Node.
class Node {
public:
    int val;
    vector<Node*> neighbors;
    Node() {
        val = 0;
        neighbors = vector<Node*>();
    }
    Node(int _val) {
        val = _val;
        neighbors = vector<Node*>();
    }
    Node(int _val, vector<Node*> _neighbors) {
        val = _val;
        neighbors = _neighbors;
    }
};
*/

class Solution {
public:
    Node* cloneGraph(Node* node) {
        if(!node){
            return nullptr;
        }

        unordered_map<Node*, Node*> oldToNew;
        queue<Node*> q;

        //create a clone of node
        oldToNew[node] = new Node(node->val);

        //push the original node to the queue
        q.push(node);

        while(!q.empty()){
            Node* curr = q.front();
            q.pop();

            //iterate through the neigbors of the current node
            for(Node* neighbor: curr->neighbors){
                //check if a clone of the neighbor node is present
                if(oldToNew.find(neighbor) == oldToNew.end()){
                    //if not clone then create a clone and push to the queue
                    oldToNew[neighbor] = new Node(neighbor->val);
                    q.push(neighbor);
                }
                //add cloned neighbor to current nodes neighbor list
                oldToNew[curr]->neighbors.push_back(oldToNew[neighbor]);
            }
        }
        return oldToNew[node];

    }
};
