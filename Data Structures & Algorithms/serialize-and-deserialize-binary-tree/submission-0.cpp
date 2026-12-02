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

class Codec {
public:

    // Encodes a tree to a single string.
    string serialize(TreeNode* root) {
        string res = "";
        queue<TreeNode*> q;

        q.push(root);

        while(!q.empty()){
            TreeNode* node = q.front();
            q.pop();

            if(res.size() > 0){
                res+=',';
            }
            if(node == NULL){
                res+='#';
            } else {
                res+=to_string(node->val);
                q.push(node->left);
                q.push(node->right);
            }
        }

        return res;
    }

    // Decodes your encoded data to tree.
    TreeNode* deserialize(string data) {

        //split characters using commas
        vector<string> parts;
        string temp = "";

        for(char ch: data){
            if(ch == ','){
                parts.push_back(temp);
                temp = "";
            } else {
                temp += ch;
            }
        }
        parts.push_back(temp); //last token

        //handle empty tree
        if(parts[0] == "#") return NULL;

        //create root node
        TreeNode* root = new TreeNode(stoi(parts[0]));

        int i = 1;

        queue<TreeNode*> q;
        q.push(root);

        //reconstruct the tree
        while(!q.empty() && i < parts.size()){
            TreeNode* node = q.front();
            q.pop();

            //left child
            if(parts[i] != "#"){
                TreeNode* left = new TreeNode(stoi(parts[i]));
                node->left = left;
                q.push(left);
            }
            i++;

            //right child
            if(parts[i] != "#"){
                TreeNode* right = new TreeNode(stoi(parts[i]));
                node->right = right;
                q.push(right);
            }
            i++;
        }

        return root;
        
    }
};
