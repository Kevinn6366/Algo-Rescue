/*
 * @lc app=leetcode.cn id=101 lang=cpp
 *
 * [101] 对称二叉树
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
    bool check(TreeNode* q,TreeNode* p){
        if(!q && !p){
            return True;    //全空自然对称
        }
        if(q->val!=p->val ||!p || !q){
            return False;
        }
        
        return check(q->left,p->right)&& check(q->right,p->left);
    }
    bool isSymmetric(TreeNode* root) {
        if(!root){
            return True;
        }
        return check(root->left,root->right);
    }
};
// @lc code=end

