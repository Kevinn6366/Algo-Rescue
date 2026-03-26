#define _CRT_SECURE_NO_WARNINGS
// Exp3-3_Hanoi
#include <stdio.h>
#include <stdlib.h>

// 定义数据元素类型 ElemType
typedef struct
{
    int n;
    char x;
    char y;
    char z;
} ElemType;

// 定义链式栈的结点结构
// 注意：这里我们定义一个新的结构体来作为链表的结点，
// 它包含一个 ElemType 类型的数据和一个指向下一个结点的指针
typedef struct _Node
{
    ElemType data;      // 数据域，存放 ElemType 类型的数据
    struct _Node* next; // 指针域，指向下一个结点
} Node;

// 定义链式栈结构体
// 通常包含一个指向栈顶元素的指针（top）
typedef struct
{
    Node *top;  // 指向栈顶结点的指针
} LinkedStack;

// ============ 函数实现 ============
void initStack(LinkedStack &stack)
{
    stack.top = NULL;  // 初始化栈顶指针为空
}

int isEmpty(LinkedStack stack)
{
    if (stack.top == NULL)
        return 1; // 如果栈顶指针为空，认为是空的

    return 0;
}

int push(LinkedStack &stack, ElemType x)
{
    // 链式栈不用判断栈是否为满
    // 1. 为新结点分配内存
    Node *newNode = (Node*)malloc(sizeof(Node));
    if(newNode == NULL)
        return 0;

    // 2. 填充新结点的数据
    newNode->data = x;

    // 3. 新结点的 next 指向当前的栈顶
    newNode->next = stack.top;

    // 4. 更新栈顶指针，使其指向新结点
    stack.top = newNode;

    return 1;
}

int pop(LinkedStack &stack, ElemType &x)
{
    // 防御性编程
    if (isEmpty(stack))
    {
        printf("Error: Stack underflow. Cannot pop from an empty stack.\n");
        return 0;  // 代表出栈失败
    }

    // 1. 保存栈顶结点的地址
    Node *temp = stack.top;

    // 2. 将栈顶指针下移
    stack.top = stack.top->next;

    // 3. 将栈顶结点的数据复制给输出参数
    x = temp->data;

    // 4. 释放原栈顶结点的内存
    free(temp);
    return 1;  // 出栈成功
}

int getTop(LinkedStack stack, ElemType &x)
{
    if (isEmpty(stack))
    {
        printf("Error: Stack is empty. No top element.\n");
        return 0;  // 代表获取栈顶元素失败
    }

    x = stack.top->data;
    return 1;  // 代表获取栈顶元素成功
}

// ============ 主函数示例 ============
int main()
{
    LinkedStack myStack;
    int num;
    
    // system("chcp 65001");

    // 初始化栈
    initStack(myStack);

    printf("请输入盘子的个数：\n");
    scanf("%d", &num);

    // 构造初始的问题结点，使其进栈
    ElemType initElem;
    initElem.n = num;   // 盘子个数
    initElem.x = 'A';   // 原杆的标志
    initElem.y = 'B';   // 中间杆（临时杆）的标志
    initElem.z = 'C';   // 目标杆的标志
    ElemType curr,tempTsk;

    push(myStack, initElem);  // 初始的问题结点进栈
    
    int step = 1;
    while (!(isEmpty(myStack))){
        pop(myStack,curr);
        if(curr.n==1){
            step++;
            printf("%4d:%c------>%c",curr.x,curr.z);
        }
        else{

            tempTsk.n=curr.n-1;
            tempTsk.n=1;
            tempTsk.x=curr.y;
            tempTsk.y=curr.x;
            tempTsk.z=curr.z;
            push(myStack,tempTsk);
            
            tempTsk.n=1;
            tempTsk.x=curr.x;
            tempTsk.y=curr.y;
            tempTsk.z=curr.z;
            push(myStack,tempTsk);
            
            tempTsk.n=curr.n-1;
            tempTsk.x=curr.x;
            tempTsk.y=curr.z;
            tempTsk.z=curr.y;
            push(myStack,tempTsk);

    }
}
    return 0;
}
