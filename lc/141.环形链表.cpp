/*

 * @lc app=leetcode.cn id=141 lang=cpp
 *
 * [141] 环形链表
 */

// @lc code=start
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode(int x) : val(x), next(NULL) {}
 * };
 */
class Solution {
public:
    bool hasCycle(ListNode *head) {
        ListNode* cur=head;
        unordered_set<ListNode*> seen;
        while(cur!=nullptr){
            if(seen.count(cur)){
            return true;
        }
          seen.insert(cur);
          cur=cur->next;
            
        }
        return false;
    }
};
// @lc code=end










//这样解时间复杂度O（N方）巧用set

// class Solution {
// public:
//     bool hasCycle(ListNode *head) {
//         ListNode* cur=head;
//         int pos=0,flag=0;
//         ListNode* mark[10010];
//         while(cur!=nullptr){
//             mark[pos]=cur;  //用辅助数组来确认是否访问过
//             for(int i=0;i<pos;i++){
//                 if(mark[i]==cur->next){
//                     flag=1;
//                     break;
//                 }
//             }
//             cur=cur->next;
//             pos++;
//             if(flag==1){
//                 break;
//             }
//         }
//         if(flag==1){
//             return true;
//         }else{
//             return false;
//         }

//     }
// };