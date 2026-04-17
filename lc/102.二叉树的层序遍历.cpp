/*
 * @lc app=leetcode.cn id=102 lang=cpp
 *
 * [102] 二叉树的层序遍历
 */

// @lc code=start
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
    vector<vector<int>> levelOrder(TreeNode* root) {
        if(root==NULL){
            return {};
        }
        vector<vector<int>> res;
        queue<TreeNode*> que;
        que.push(root);
        while(!que.empty()){       
            vector<int> currentNode;
            int curSize=que.size();
            for(int i=0;i<curSize;i++){
                TreeNode* cur=que.front();
                que.pop();
                currentNode.push_back(cur->val);
                if(cur->left){
                    que.push(cur->left);
                 }
                if(cur->right){
                    que.push(cur->right);
                }
            }
            res.push_back(currentNode);
        }
          return res;
    }
};
// @lc code=end

