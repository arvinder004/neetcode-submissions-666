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
    unordered_map<TreeNode*, int> memo;

    int dfs(TreeNode* root){
        //base case
        if(root == nullptr){
            return 0;
        }

        //if we have already calculated this subtree, reuse its result
        if(memo.find(root) != memo.end()){
            return memo[root];
        }

        //option 1: rob the current node
        //since we rob it, we must skip the children and move directly to its grandchildren
        int take = root->val;

        if(root->left){
            take += dfs(root->left->left);
            take += dfs(root->left->right);
        }

        if(root->right){
            take += dfs(root->right->left);
            take += dfs(root->right->right);
        }



        //option 2: skip the current node
        //we are now free to rob either of its children
        int skip = dfs(root->left) + dfs(root->right);

        //store and return the maximum money obtainable
        return memo[root] = max(take, skip);
    }

    int rob(TreeNode* root) {
        return dfs(root);
    }
};