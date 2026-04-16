/* * @lc app=leetcode.cn id=234 lang=cpp
 *
 * [234] 回文链表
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
    bool isPalindrome(ListNode* head) {
        ListNode* cur=head;
        int cnt=0;
        while(cur!=nullptr){
            cur=cur->next;
            cnt++;
        }
        int mid=cnt/2;
        cur=head;
        for(int i=0;i<mid;i++){
            cur=cur->next;//找到中点
        }
        ListNode* prev =nullptr;
        
        while(cur!=nullptr){
            ListNode* tm=cur->next;
            cur->next=prev;
            prev=cur;
            cur=tm;                //反转链表
        }
        ListNode* cur1=prev;
        ListNode* cur2=head;
        while(cur1!=nullptr){
            if(cur1->val!=cur2->val){
                return false;
            }
            cur1=cur1->next;
        cur2=cur2->next;
        }
        
        return true;


       
    }
};
// @lc code=end


//用辅助空间完成的方法
//  int arr[100005];
//         int cnt=0;
//         ListNode* curA=head;
//         while(curA!=nullptr){
//             arr[cnt]=curA->val;
//             curA=curA->next;
//             cnt++;
//         }
//        int  ptfront=0,ptpri=cnt-1;
//        while(ptfront<ptpri){
//         if(arr[ptfront]!=arr[ptpri]){
//             return false;
//         }
//         ptfront++,ptpri--;
//        }    
//        return true; 
