// /**
//  * Definition for singly-linked list.
//  * struct ListNode {
//  *     int val;
//  *     ListNode *next;
//  *     ListNode() : val(0), next(nullptr) {}
//  *     ListNode(int x) : val(x), next(nullptr) {}
//  *     ListNode(int x, ListNode *next) : val(x), next(next) {}
//  * };
//  */
// class Solution {
// public:
//     ListNode* reverseList(ListNode* head) {
//        ListNode* cur= head;//别弄丢头节点
//        int cnt=0;
//        int aux[5100]={0};  //cpp语法 注意注意
//        while(cur!=NULL){
//             aux[cnt]=cur->val;
//             cur=cur->next;
//             cnt++;
//        }//把数字逆序放入数组
//        //创建新链表 正序输入逆序数组 以便遍历需要
//        ListNode* fakehead=new ListNode(0);//创建新链表的虚拟的头节点
//        ListNode* cur2 = fakehead;  
//        for(int i=cnt;i>=0;i--){
//             ListNode* newnode=new ListNode(aux[i]);//创建一个新的节点
//             cur2->next=newnode;
//             cur2=cur2->next;
//        }
//                                          //然后返回输出就行了，注意 
//         return fakehead->next;

   
//     }
// };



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



 //双指针解法
class Solution {
public:
    ListNode* reverseList(ListNode* head) {
        ListNode* prev=nullptr; //维护“昨天”
        ListNode* cur=head;  //指针指向头节点
        while(cur!=nullptr){
            ListNode* tm=cur->next;// 暂时存一下明天
            cur->next=prev;       //把今天指向昨天即断开
            prev=cur;               //到了第二天了
            cur=tm;             //到了第二天了 昨天的明天变成今天
        }
        return prev;
    }
};