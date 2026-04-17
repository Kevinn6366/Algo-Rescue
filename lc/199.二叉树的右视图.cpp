/*
 * @lc app=leetcode.cn id=199 lang=cpp
 *
 * [199] 二叉树的右视图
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
    vector<int> rightSideView(TreeNode* root) {
        queue<TreeNode*> TreQue;
        vector<int> ans;
        TreQue.push(root);
        while(!TreQue.empty()){
            int size = TreQue.size();
            for(int i=0;i<size;i++){
            TreeNode* cur=TreQue.front();
            TreQue.pop();
            TreQue.push(cur->left);
            TreQue.push(cur->right);
            if(i==size-1){
                ans.pushback(cur->val);
            }
            }     
        }
        return ans;
    }
};
// @lc code=end

