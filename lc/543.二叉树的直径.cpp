/*
 * @lc app=leetcode.cn id=543 lang=cpp
 *
 * [543] 二叉树的直径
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
    int maxdepth=0;
    int getmax(TreeNode* root){
        int leftdepth=getmax(root->left);
        int rightdepth=getmax(root->right);
        maxdepth=max(leftdepth+rightdepth,maxdepth);
        return max(leftdepth,rightdepth)+1;
    }

    int diameterOfBinaryTree(TreeNode* root) {
        if(root==NULL){
            return NULL;
        }
        getmax(root);
        return maxdepth;
    }

   
};
// @lc code=end

