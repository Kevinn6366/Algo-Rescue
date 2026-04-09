/*
 * @lc app=leetcode.cn id=19 lang=cpp
 *
 * [19] 删除链表的倒数第 N 个结点
 */

// @lc code=start
/**
 * Definition for singly-linked list.
 * struct ListNode {
 *     int val;
 *     ListNode *next;
 *     ListNode() : val(0), next(nullptr) {}
 *     ListNode(int x) : val(x), next(nullptr) {}
 *     ListNode(int x, ListNode *next) : val(x), next(next) {}
 * };
 */
class Solution {
public:
    ListNode* removeNthFromEnd(ListNode* head, int n) {
        ListNode* dummy=new ListNode(0,head);
        ListNode* fast=dummy;
        ListNode* slow=dummy;
        for(int i=0;i<=n;i++){
            fast=fast->next;
        }
        while(fast!=nullptr){
            fast=fast->next;
            slow=slow->next;//慢指针找到删除节点的前驱
        }
        slow->next=slow->next->next;
        ListNode* re=dummy->next;
        ListNode* node2delete=dummy;
        delete node2delete;
        return re;
        



      
     
    }
};
// @lc code=end


//反转链表逃课做的 还是得学学快慢指针

//   ListNode* prev=nullptr;
//         ListNode* cur=head;
//         while(cur!=nullptr){
//             ListNode* tm=cur->next;
//             cur->next=prev;
//             prev=cur;   
//             cur =tm;     //反转链表先
//         }
//         //此时prev是反转链表的头节点
//         //删除节点操作
//         ListNode* temp=prev;
//         if(n==1){
//             ListNode* Node2Delete=prev;
//             prev=prev->next ;  //万一是删除倒数第一个节点,直接移动反转后的“头”指针
//             delete Node2Delete;
//         }else{
//             for(int i=1;i<n-1;i++){   //从反转后的头节点往后遍历
//             temp=temp->next;  
//         }
//         ListNode* Node2Delete =temp->next;
//         temp->next=temp->next->next;
//         delete Node2Delete;
//     }

//         //删除节点,但是仅限于中间的节点
//         //删除链表 然后再转回来
//         ListNode* prev1=nullptr;
//         ListNode* cur1=prev;
//         while(cur1!=nullptr){
//             ListNode* tm=cur1->next;
//             cur1->next=prev1;
//             prev1=cur1;   
//             cur1 =tm;     //反转链表先
//         }
//         return prev1;


