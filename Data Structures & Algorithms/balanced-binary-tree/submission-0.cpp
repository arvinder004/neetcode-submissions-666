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
public:

    //DFS returns the height of the subtree if it is balanced
    // returns -1 if the subtree is NOT height-balanced
    int dfs(TreeNode* root){
        //base case
        //an empty subtree has height 0.
        //and empty subtree is considered balanced
        if(root == nullptr){
            return 0;
        }

        //STEP 1: Calculate the height of the left subtree
        int left = dfs(root->left);

        //if the left subtree is already unbalanced the current subtree will also be unbalanced...no need to perform futher calculations
        if(left == -1){
            return -1;
        }

        // STEP 2: Calculate the height of the right subtree
        int right = dfs(root->right);

        //if the right subtree is already unbalanced, the current subtree will also be unbalanced
        if(right == -1){
            return -1;
        }

        //STEP 3: Check whether the current node is balanced.
        //the difference between left and right must be at most 1
        if(abs(left - right) > 1){
            return -1;
        }

        //STEP 4: return the height of the current subtree
        //height = 1(current node) + maximum height between the left and right subtrees
        return 1 + max(left, right);
    }

    bool isBalanced(TreeNode* root) {
        //if dfs returns -1, the tree is unbalanced.
        //otherwise dfs returns a valid height, meaning the entire tree is balanced
        return dfs(root) != -1;
    }
};
