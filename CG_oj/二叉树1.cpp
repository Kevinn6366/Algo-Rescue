#define _CRT_SECURE_NO_WARNINGS
// Exp4-1_BiTree

#include <stdio.h>
#include <stdlib.h>

#define QUEUE_MAX_LENGTH 20

FILE *fpTo;  // 定义指向结果文件 ret4-1.dat 的文件指针

// 二叉树结点的定义
typedef struct _BiNode
{
    char data;
    struct _BiNode *lchild;
    struct _BiNode *rchild;
}BiNode, *BiTree;        // BiTree 完全等价于 BiNode *

/////////////////////////////////////////////////////////////////



// 固定长度的循序顺序队列结构体
typedef struct
{
    BiTree data[QUEUE_MAX_LENGTH];
    int front;
    int rear;
} SeqQueue;

/////////////////////////////////////////////////////////////////


// 数据栈结点结构体
typedef struct DataNode
{
    char data;
    struct DataNode *next;
} DataStackNode;

// 数据栈结构体
typedef struct
{
    DataStackNode *top;
} DataLinkedStack;

/////////////////////////////////////////////////////////////////

// 指针栈结点结构体
typedef struct PtrNode
{
    BiTree data;
    struct PtrNode *next;
} PtrStackNode;

// 指针栈结构体
typedef struct
{
    PtrStackNode *top;
} PtrLinkedStack;

/////////////////////////////////////////////////////////////////

// 初始化为空栈
void initDataStack(DataLinkedStack &stack)
{
    stack.top = NULL;
}

/* 进栈一个元素 */
void pushDataStack(DataLinkedStack &stack, char e)
{
    DataStackNode *p;

    // 开辟空间，构造结点
    p = (DataStackNode *)malloc(sizeof(DataStackNode));
    p->data = e;
    p->next = NULL;

    // 入栈
    p->next = stack.top;
    stack.top = p;
}

/* 出栈一个元素 */
int popFromDataStack(DataLinkedStack &S, char &e)
{
    DataStackNode *p;

    if (NULL != S.top)
    {
        p = S.top;
        S.top = p->next;

        e = p->data;
        free(p);

        return 1;        // 出栈成功
    }
    else
        return 0;        // 栈为空，出栈失败
}

/* 判断数据栈是否为空 */
int isEmptyDataStack(DataLinkedStack S)
{
    if (NULL == S.top)
        return 1;        // 栈为空，则返回1
    else
        return 0;        // 否则， 返回0
}

//////////////////////////////////////////////////////////

// 初始化为空栈
void initPtrStack(PtrLinkedStack &stack)
{
    stack.top = NULL;
}

/* 进栈一个元素 */
void pushToPtrStack(PtrLinkedStack &stack, BiTree e)
{
    PtrStackNode *p;

    // 开辟空间，构造结点
    p = (PtrStackNode *)malloc(sizeof(PtrStackNode));
    p->data = e;
    p->next = NULL;

    // 入栈
    p->next = stack.top;
    stack.top = p;
}

/* 出栈一个元素 */
int popFromPtrStack(PtrLinkedStack &stack, BiTree &e)
{
    PtrStackNode *p;

    if (NULL != stack.top)
    {
        p = stack.top;
        stack.top = p->next;

        e = p->data;
        free(p);

        return 1;        // 出栈成功
    }
    else
        return 0;        // 栈为空，出栈失败
}

/* 判断指针栈是否为空 */
int isEmptyPtrStack(PtrLinkedStack stack)
{
    if (NULL == stack.top)
        return 1;        // 栈为空，则返回1
    else
        return 0;        // 否则， 返回0
}

/* 获取栈顶 */
int getTopOfPtrStack(PtrLinkedStack stack, BiTree &e)
{
    if (NULL != stack.top)
    {
        e = stack.top->data;
        return 1;        // 栈不为空，获取栈顶成功，则返回1
    }
    else
        return 0;        // 否则， 返回0
}

//////////////////////////////////////////////////////////

// 判断队列是否为空
int queueIsEmpty(SeqQueue queue)
{
    if (queue.front == queue.rear)
        return 1;
    else
        return 0;
}

// 判断队列是否为满
int queueIsFull(SeqQueue queue)
{
    if (queue.front == (queue.rear + 1) % QUEUE_MAX_LENGTH)
        return 1;
    else
        return 0;
}

// 当前队列中有多少个元素
int getElemNum(SeqQueue queue)
{
    return (queue.rear - queue.front + QUEUE_MAX_LENGTH) % QUEUE_MAX_LENGTH;
}

// 初始化为空队列
void initQueue(SeqQueue &queue)
{
    queue.front = queue.rear = QUEUE_MAX_LENGTH - 1;
}

/* 进队一个元素 */
int inQueue(SeqQueue &queue, BiTree e)
{
    if (1 == queueIsFull(queue))
        return 0;            // 队列已满，无法进队
    else
    {
        queue.rear = (queue.rear + 1) % QUEUE_MAX_LENGTH;
        queue.data[queue.rear] = e;

        return 1;            // 进队成功
    }
}

/* 出队一个元素 */
int outQueue(SeqQueue &queue, BiTree &e)
{
    if (1 == queueIsEmpty(queue))
        return 0;            // 队列已空，无法出队
    else
    {
        queue.front = (queue.front + 1) % QUEUE_MAX_LENGTH;
        e = queue.data[queue.front];

        return 1;            // 出队成功
    }
}

/* 读取队头和队尾元素的信息（不出队列） */
int getFrontRear(SeqQueue queue, BiTree &ef, BiTree &er)
{
    if (1 == queueIsEmpty(queue))
        return 0;            // 队列已空，无队头和队尾
    else
    {
        ef = queue.data[queue.front + 1];
        ef = queue.data[queue.rear];

        return 1;
    }
}

//////////////////////////////////////////////////////////

// 根据二叉树的完整先序序列，递归创建二叉树的二叉链表存储结构
BiNode *createBiTree(FILE *fp)
{
    char ch;
    BiNode *p;

    // 从文件中依次读取各个结点值（空树为#）
    ch = fgetc(fp);

    if ('#' != ch)
    {
        // 开辟空间，构造结点，最后递归创建左右子树
        p = (BiNode *)malloc(sizeof(BiNode));
        p->data = ch;

        // 递归创建ch结点的左子树
        p->lchild = createBiTree(fp);

        // 递归创建ch结点的右子树
        p->rchild = createBiTree(fp);

        return p;
    }
    else
        return NULL;
}

// 递归方式先序遍历
// 此函数中，需要使用 fprintf(fpTo, "%2c", root->data); 语句将遍历结果写入到 fpTo 所指的文件。
void preOrder(BiTree root)
{
    // 遍历过程中，输出到控制台的同时，将结果写入到 fpTo 所指的文件。
    printf("%2c",root->data);
    fprintf(fpTo, "%2c", root->data);
    preOrder(root->lchild);
    preOrder(root->rchild);
}

// 递归方式中序遍历
// 此函数中，需要使用 fprintf(fpTo, "%2c", root->data); 语句将遍历结果写入到 fpTo 所指的文件。
void inOrder(BiTree root)
{
    // 遍历过程中，输出到控制台的同时，将结果写入到 fpTo 所指的文件。
    preOrder(root->lchild);
    printf("%2c",root->data);
    fprintf(fpTo, "%2c", root->data);
    preOrder(root->rchild);


}

// 递归方式后序遍历
// 此函数中，需要使用 fprintf(fpTo, "%2c", root->data); 语句将遍历结果写入到 fpTo 所指的文件。
void postOrder(BiTree root)
{
    // 遍历过程中，输出到控制台的同时，将结果写入到 fpTo 所指的文件。
    preOrder(root->lchild);
    preOrder(root->rchild);
    printf("%2c",root->data);
    fprintf(fpTo, "%2c", root->data);
}

// Function3--非递归方式前序遍历
void nonRecursionPreOrder(BiTree root)
{
    PtrLinkedStack ptrStack;
    BiTree subRoot=NULL;

    // 先将栈初始化为空
    initPtrStack(ptrStack);

    // 先序遍历时，根应最先访问，所以先将根结点输出
    printf("%2c", root->data);
    // 输出到控制台的同时，将结果写入指定文件
    fprintf(fpTo, "%2c", root->data);

    // 再将右子树和左子树根结点的地址，依次进指针栈ptrStack
    if (NULL != root->rchild)
        pushToPtrStack(ptrStack, root->rchild);

    if (NULL != root->lchild)
        pushToPtrStack(ptrStack, root->lchild);

    // 当PLStack栈不为空时，说明还有子树没有遍历
    while (0 == isEmptyPtrStack(ptrStack))
    {
        // 出栈一个元素（某棵子树根结点的地址）
        popFromPtrStack(ptrStack, subRoot);

        // 先将根结点的值输出
        printf("%2c", subRoot->data);
        // 输出到控制台的同时，将结果写入指定文件
        fprintf(fpTo, "%2c", subRoot->data);

        // 再将右子树和左子树根结点的地址，依次进指针栈ptrStack
        if (NULL != subRoot->rchild)
            pushToPtrStack(ptrStack, subRoot->rchild);

        if (NULL != subRoot->lchild)
            pushToPtrStack(ptrStack, subRoot->lchild);
    }
}

// Function4--非递归方式中序遍历
void nonRecursionInOrder(BiTree root)
{
    PtrLinkedStack ptrStack;        // 定义一个结点指针型栈
    BiTree outElem, topElem;    // 分别用来保存出栈元素和栈顶元素

    // 先将栈初始化为空
    initPtrStack(ptrStack);

    // 二叉树的根进栈
    if (NULL != root)
        pushToPtrStack(ptrStack, root);

    // 当PLStack栈不为空时，说明还有子树没有遍历
    while (0 == isEmptyPtrStack(ptrStack))
    {
        // 出栈一个元素（某棵子树根结点的地址）
        popFromPtrStack(ptrStack, outElem);

        // 如果出栈的是叶子结点，则直接输出；
        if (NULL == outElem->lchild && NULL == outElem->rchild)
        {
            printf("%2c", outElem->data);
            // 输出到控制台的同时，将结果写入指定文件
            fprintf(fpTo, "%2c", outElem->data);
        }
        else
        {

             PtrLinkedStack ptrstk;
             BiTree outelem,tpelem;
            initPtrStack(ptrStack);
           
            // 则说明其左子树已遍历完成，直接输出该根的值即可；
            while(0==isEmptyPtrStack(ptrstk)){
                popFromPtrStack(ptrstk,outelem);
                if(outelem->lchild==NULL && outelem->rchild==NULL){
                    printf("%2c", outElem->data);
                    fprintf(fpTo, "%2c", outElem->data);
                } // 如果出栈的结点不是叶子，但是它和当前栈顶构成父子关系，
                else{
                    if(1==getTopOfPtrStack(ptrStack,tpelem)) {       //拿到tpelem
                        if (outElem == topElem)
                {
                    printf("%2c", outElem->data);
                    fprintf(fpTo, "%2c", outElem->data);
                    
                    popFromPtrStack(ptrStack, topElem); // 把那个多余的标记弹掉，防止死循环
                    continue; 
                }





                    }        
                    
                    
                    
                    
                    
                    
                    
                    
                    
                    
                  








                }




            }

            if (1 == getTopOfPtrStack(ptrStack, topElem))
            {
                // 构成父子关系，则直接输出
                
                // 等于自己，说明出栈结点无右孩子，当前栈顶是多进栈的
                // 如果出栈的结点和当前栈顶一样，说明该根结点是第二次出栈；
                // 也直接输出，然后再出栈一个元素扔掉；
                // 即扔掉重复进栈的那个根，因为该结点是因为当前结点无右孩子而多进栈的。
                
                // 否则，出栈元素必须分解为三部分，并按“右根左”的顺序进栈。

                










                
            }
            else
            {
                // 出栈元素必须分解为三部分，并按“右根左”的顺序进栈。
                if (NULL != outElem->rchild)
                    pushToPtrStack(ptrStack, outElem->rchild);        // 右子树的根进栈
                else
                {
                    // 如果右子树的为空，则将根多进一次
                    pushToPtrStack(ptrStack, outElem);
                }

                pushToPtrStack(ptrStack, outElem);                // 二叉树的根进栈

                if (NULL != outElem->lchild)
                    pushToPtrStack(ptrStack, outElem->lchild);        // 左子树的根进栈    
            }
        }
    }
}

/*    下面这个函数，也可以进行非递归中序遍历，
    但是在遍历过程中，二叉链表将被破坏，所以一般不用这种方法！*/
    // 会破坏二叉链表存储结构的非递归方式中序遍历
void problematicNonRecursionInOrder(BiTree root)
{
    PtrLinkedStack ptrStack;    // 定义一个结点指针型栈
    BiTree leftChild;

    // 先将栈初始化为空
    initPtrStack(ptrStack);

    // 二叉树的根进栈
    if (NULL != root)
        pushToPtrStack(ptrStack, root);

    // 当PLStack栈不为空时，说明还有子树没有遍历
    while (0 == isEmptyPtrStack(ptrStack))
    {
        BiTree p=NULL;

        // 出栈一个元素（某棵子树根结点的地址）
        popFromPtrStack(ptrStack, p);

        // 如果该根结点的左右子树都不存在（即为孤立结点），则直接输出；
        // 否则，必须分解为三部分按“右根左”的顺序进栈。
        // 注意：根结点也作为一个单独的子树，所以其左右指针域应先设置为NULL。
        if (NULL == p->lchild && NULL == p->rchild)
        {
            printf("%2c", p->data);
            // 输出到控制台的同时，将结果写入指定文件
            fprintf(fpTo, "%2c", p->data);
        }
        else
        {
            leftChild = p->lchild;                    // 先保留左子树根的地址

            if (NULL != p->rchild)
                pushToPtrStack(ptrStack, p->rchild);    // 右子树的根进栈

            p->lchild = NULL;
            p->rchild = NULL;
            pushToPtrStack(ptrStack, p);                // 二叉树的根进栈

            if (NULL != leftChild)
                pushToPtrStack(ptrStack, leftChild);    // 左子树的根进栈
        }
    }
}

// Function5--非递归方式后序遍历
void nonRecursionPostOrder(BiTree root)
{
    DataLinkedStack dataStack;        // 定义一个输出数据栈
    PtrLinkedStack ptrStack;            // 定义一个结点指针型栈

    // 先将两个栈都初始化为空
    initDataStack(dataStack);
    initPtrStack(ptrStack);

    // 后序遍历时，根应最后访问，所以先将根结点的值进数据栈DLStack
    pushDataStack(dataStack, root->data);

    // 再将左子树和右子树根结点的地址，依次进指针栈PLStack
    if (NULL != root->lchild)
        pushToPtrStack(ptrStack, root->lchild);

    if (NULL != root->rchild)
        pushToPtrStack(ptrStack, root->rchild);

    // 当PLStack栈不为空时，说明还有子树没有遍历
    while (0 == isEmptyPtrStack(ptrStack))
    {
        BiTree pNode=NULL;

        // 出栈一个元素（某棵子树根结点的地址）
        popFromPtrStack(ptrStack, pNode);

        // 先将根结点的值进数据栈DLStack
        pushDataStack(dataStack, pNode->data);

        // 再将左子树和右子树根结点的地址，依次进指针栈PLStack
        if (NULL != pNode->lchild)
            pushToPtrStack(ptrStack, pNode->lchild);

        if (NULL != pNode->rchild)
            pushToPtrStack(ptrStack, pNode->rchild);
    }

    // 数据栈dataStack依次出栈，即可得到后序遍历序列
    while (0 == isEmptyDataStack(dataStack))
    {
        char value=' ';

        // 出栈一个元素（某结点的值），并输出
        popFromDataStack(dataStack, value);
        printf("%2c", value);
        // 输出到控制台的同时，将结果写入指定文件
        fprintf(fpTo, "%2c", value);
    }
}

// Function6--层次遍历(要使用队列，请先构造一个队列)
void hierarchicalOrder(BiTree root)
{
    BiTree pNode=NULL;
    SeqQueue queue;

    // 初始化为空队列
    initQueue(queue);

    // 树根结点的地址先进队
    inQueue(queue, root); 

    // 只要队列不为空，则一直循环
    while(!queueIsEmpty(queue)){
        outQueue(queue,pNode);  //出队
        printf("%2c", pNode->data);
        fprintf(fpTo, "%2c", pNode->data);
        if(NULL !=pNode->lchild){
            inQueue(queue,pNode->lchild);
        }
        if(NULL !=pNode->rchild){
            inQueue(queue,pNode->rchild);
        }
    }

}

// 递归方式销毁二叉树(即遍历回收二叉链表中的所有结点空间)
void destroy(BiTree root)
{
    if (NULL != root)
    {
        if (NULL != root->lchild)        // 左子树不为空，则递归销毁左子树
            destroy(root->lchild);

        if (NULL != root->rchild)        // 右子树不为空，则递归销毁右子树
            destroy(root->rchild);

        printf("%c node has been freed!\n", root->data);
        free(root);        // 最后直接释放根结点
    }
}

// 功能菜单
void menu()
{
    printf("\n\t************************Binary Linked List************************\n");
    printf("\t*    1--Read data from a file to create a binary tree            *\n");
    printf("\t*    2--PreOrder, InOrder and PostOrder traversal by recursion   *\n");
    printf("\t*    3--PreOrder traversal by non-recursion                      *\n");
    printf("\t*    4--InOrder traversal by non-recursion                       *\n");
    printf("\t*    5--PostOrder traversal by non-recursion                     *\n");
    printf("\t*    6--Hierarchical traversal (using queue)                     *\n");
    printf("\t*    7--Destroy the entire binary tree                           *\n");
    printf("\t*    8--Clear screen                                             *\n");
    printf("\t*    0--Exit program                                             *\n");
    printf("\t******************************************************************\n");
    printf("\tPlease select a menu item:");
}

int main()
{
    int choice;
    char c;
    BiTree root = NULL;        // BiTree 完全等价于 BiNode *
    FILE *fpFrom;

    system("chcp 65001");  // 设置window控制台（CMD或命令行窗口）为UTF-8格式

    // 打开写入结果的文件
    fpTo = fopen("ret4-1.dat", "w");
    if (NULL == fpTo)
    {
        printf("Failed to open the file saving the result!\n");
        return 0;
    }

    while (1)
    {
        menu();
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            if (NULL != root)
            {
                printf("The current binary tree is not empty, please destroy it before rebuild!\n");
            }
            else
            {
                // 因为createBiTree()函数递归时要不断从文件中读取字符，所以先打开文件
                // 如果在createBiTree()函数中每读一个字符，就打开并关闭文件一次，则效率太低
                fpFrom = fopen("BT.dat", "r");
                if (NULL == fpFrom)
                {
                    printf("File containing complete PreOrdered sequence cannot be opened, binary tree creation failed!\n");
                    break;
                }

                root = createBiTree(fpFrom);

                fclose(fpFrom);
                printf("Binary tree created successfully!\n");
            }
            break;

        case 2:
            if (NULL != root)
            {
                printf("The PreOrdered sequence is as follows:");
                fprintf(fpTo, "The PreOrdered sequence is as follows:");
                preOrder(root);

                printf("\nThe InOrdered sequence is as follows:");
                fprintf(fpTo, "\nThe InOrdered sequence is as follows:");
                inOrder(root);

                printf("\nThe PostOrdered sequence is as follows:");
                fprintf(fpTo, "\nThe PostOrdered sequence is as follows:");
                postOrder(root);

                printf("\n");
                fprintf(fpTo, "\n");
            }
            else
                printf("The current binary tree is empty, please create the binary tree first!\n");
            break;

        case 3:
            if (NULL != root)
            {
                printf("The non-recursive PreOrdered sequence is as follows:\n");
                fprintf(fpTo, "The non-recursive PreOrdered sequence is as follows:\n");
                nonRecursionPreOrder(root);
                printf("\n");
                fprintf(fpTo, "\n");
            }
            else
                printf("The current binary tree is empty, please create the binary tree first!\n");
            break;

        case 4:
            if (NULL != root)
            {
                printf("The non-recursive InOrdered sequence is as follows:\n");
                fprintf(fpTo, "The non-recursive InOrdered sequence is as follows:\n");
                nonRecursionInOrder(root);
                printf("\n");
                fprintf(fpTo, "\n");
            }
            else
                printf("The current binary tree is empty, please create the binary tree first!\n");
            break;

        case 5:
            if (NULL != root)
            {
                printf("The non-recursive PostOrder sequence is as follows:\n");
                fprintf(fpTo, "The non-recursive PostOrder sequence is as follows:\n");
                nonRecursionPostOrder(root);
                printf("\n");
                fprintf(fpTo, "\n");
            }
            else
                printf("The current binary tree is empty, please create the binary tree first!\n");
            break;

        case 6:
            if (NULL != root)
            {
                printf("The hierarchical ordered sequence is as follows:\n");
                fprintf(fpTo, "The hierarchical ordered sequence is as follows:\n");
                hierarchicalOrder(root);
                printf("\n");
                fprintf(fpTo, "\n");
            }
            else
                printf("The current binary tree is empty, please create the binary tree first!\n");
            break;

        case 7:
            if (NULL != root)
            {
                destroy(root);
                root = NULL;
                printf("The binary tree destroyed successfully!\n");
            }
            else
                printf("The current binary tree is empty, no need to destroy!\n");
            break;

        case 8:
            system("cls");
            break;

        case 0:
            // 关闭保存结果的文件后，再退出程序
            fclose(fpTo);
            exit(0);
            break;

        default:
            // If the user enters an alphabetic menu item instead of an integer, 
            // the buffer needs to be emptied
            while ((c = getchar()) != '\n' && c != EOF);
            printf("The menu item you entered does not exist, please select it again!\n");
        }
    }
    return 0;
}
