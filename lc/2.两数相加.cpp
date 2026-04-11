/*
 * @lc app=leetcode.cn id=2 lang=cpp
 *
 * [2] 两数相加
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
    ListNode* addTwoNumbers(ListNode* l1, ListNode* l2) {
        ListNode* dummy =new ListNode (-1);
        ListNode* cur=dummy;
        int carry=0;     //处理进位的项

        while(l1!=nullptr || l2!=nullptr || carry!=0 ){    //注意，大一统方法就是控制两位数加减 同时考虑到了最后一位有进位的情况
            int val1=0;
            if(l1!=nullptr){
                val1=l1->val;
            }
            int val2=0;
            if(l2!=nullptr){
                val2=l2->val;//反正没有数字就默认为0咯
            }
            int sum=val1+val2+carry;
            carry=sum / 10;
            cur->next= new ListNode (sum%10);
            cur=cur->next;
            if(l1!=nullptr){
                l1=l1->next;
            }
            if(l2!=nullptr){
                l2=l2->next;
            }
           
        }
         return dummy->next;
        
    }
};
// @lc code=end

// ListNode* l1cur = l1;
        // ListNode* l2cur = l2;
        // int arr[105];
        // int cnt = 0;
        // int flag = 0; // 是否进位

        // // 1. 两个链表都有值的部分
        // while (l1cur != nullptr && l2cur != nullptr) {
        //     int num = l1cur->val + l2cur->val; 
        //     if (flag == 1) {
        //         num++;
        //     }
        //     if (num >= 10) {
        //         num = num % 10;
        //         arr[cnt] = num;
        //         flag = 1;
        //     } else {
        //         arr[cnt] = num;
        //         flag = 0;
        //     }
        //     l1cur = l1cur->next;
        //     l2cur = l2cur->next;
        //     cnt++;
        // }

        // // 2. 处理 l2 剩余的部分
        // while (l2cur != nullptr) {
        //     // 不管进不进位，都要加上当前的 flag，然后再判断
        //     int num = l2cur->val + flag; 
        //     if (num >= 10) {
        //         num = num % 10;
        //         arr[cnt] = num;
        //         flag = 1;
        //     } else {
        //         arr[cnt] = num;
        //         flag = 0;
        //     }
        //     l2cur = l2cur->next;
        //     cnt++;
        // }

        // // 处理l1剩余的部分
        // while (l1cur != nullptr) {
        //     int num = l1cur->val + flag; 
        //     if (num >= 10) {
        //         num = num % 10;
        //         arr[cnt] = num;
        //         flag = 1;
        //     } else {
        //         arr[cnt] = num;
        //         flag = 0;
        //     }
        //     l1cur = l1cur->next;
        //     cnt++;
        // }

        // // 4. 处理最后的进位
        // if (flag == 1) {
        //     arr[cnt] = 1;
        //     cnt++;
        // }

        // ListNode* fakenode = new ListNode(-1); // 虚拟头节点
        // ListNode* tail = fakenode; // tail 指针用于追加新节点

        // for (int i = 0; i < cnt; i++) {
        //     ListNode* newnode = new ListNode(arr[i]); 
        //     tail->next = newnode; 
        //     tail = tail->next;    
        // }

        // return fakenode->next; 