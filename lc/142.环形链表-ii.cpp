/*
 * @lc app=leetcode.cn id=142 lang=cpp
 *
 * [142] 环形链表 II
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
class Solution {//哈希表141用过了 这题用快慢指针吧
public:
    ListNode *detectCycle(ListNode *head) {
        int pos=0;
        ListNode* fast=head;
        ListNode* slow=head;
        while(fast!=nullptr && fast->next != nullptr){
             slow=slow->next;//慢指针一步
             fast=fast->next->next;//快指针两步
             if(fast==slow){//相遇了
                fast=head;
                while(fast!=slow){
                    fast=fast->next;
                    slow=slow->next;
                    
                }
                return fast;
             }

        }
        return nullptr;
      
      
        
    }
};
// @lc code=end

