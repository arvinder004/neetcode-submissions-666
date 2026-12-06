/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
    // the root is always a good node
    // use dfs to traverse the binary tree
    // maintain maxSoFar, representing the maximum value encountered along the path from the root to the current node

    //AT EVERY NODE
    //---1---check whether the current node is good
            //a node is good if: currentNode.val >= maxSoFar
    
    //---2---update the maximum value
            //newMax = max(maxSoFar, currentNode.val);
    
    //---3---continue dfs
            //pass newMax to left and right children
            //even if a node is not good, continue traversing its children because they might still be good.

    //---4---maintaining the answer
            //maintain a class-level variable count
            //increment it whenever a good node is found
            //return the count after dfs finishes
public:
    int count = 0;

    void dfs(TreeNode* node, int maxSoFar){
        //base case
        if(node == nullptr){
            return;
        }

        //check whether the node is good or not
        if(node->val >= maxSoFar){
            //node is good
            count++;
        }

        //update the maximum value encountered so far
        int newMax = max(maxSoFar, node->val);

        dfs(node->left, newMax);
        dfs(node->right, newMax);
    }

    int goodNodes(TreeNode* root) {
        dfs(root, root->val);

        return count;
    }
};
