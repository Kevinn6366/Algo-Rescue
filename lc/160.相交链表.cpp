/*
 * @lc app=leetcode.cn id=160 lang=cpp
 *
 * [160] 相交链表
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
    ListNode *getIntersectionNode(ListNode *headA, ListNode *headB) {
        int lenA=0,lenB=0;
        ListNode* curA=headA;
        ListNode* curB=headB;
        while(curA!=nullptr){
            curA=curA->next;
            lenA++;
        }
        while(curB!=nullptr){
            curB=curB->next;
            lenB++;
        }
        int div=lenA-lenB;//算出A与B的路程差 
                           //如果div>0说明A的链表长度比B长，A得先走。反之亦然

        curA=headA;
        curB=headB;                   
        if(div>0){       //A比B多div步
            for(int i=0;i<div;i++){
                curA=curA->next;
            }
        }else if(div<0){
            for(int i=0;i<-div;i++){
                curB=curB->next;
            }
            
        }
        //这时候两个距离差消除了
        while(curA!=nullptr ){
            if(curA==curB){
                return curA;
            }
            curA=curA->next;
            curB=curB->next;
        }
        return nullptr;
        
       
        
    }
};
// @lc code=end

