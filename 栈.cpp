#define _CRT_SECURE_NO_WARNINGS
// Exp3-1_LinkedStack
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STU_ID_MAXLEN 16
#define STU_NAME_MAXLEN 20

// 学生结构体
typedef struct
{
    char stuId[STU_ID_MAXLEN];
    char name[STU_NAME_MAXLEN];
    char gender;
    float score;
} Stu;

// 链式栈结点的结构体
typedef struct LinkedStackNode
{
    Stu data;                        // 当前结点中存储的学生数据
    struct LinkedStackNode *next;                // 下一个结点的地址
} LSNode;

// 链式栈的结构体
typedef struct 
{
    LSNode *top;                    // 栈顶指针（相当于无头结点单链表的头指针）
} LinkedStack;

Stu *ps;    // 指向备用同学数组
int stuNum;    // 备用同学的数量

// 获得备用同学的数据 
void loadAllStudent()
{
    FILE *fp;
    int i = 0;

    if ((fp = fopen("allStu.dat", "rb")) == NULL)
    {
        printf("Failed to open the data file, failed to save the student information!");
        return;
    }

    // 开始读文件，先读人数，根据人数开辟空间的大小 
    fread(&stuNum, sizeof(int), 1, fp);
    ps = (Stu *)malloc(sizeof(Stu)*stuNum);

    while (i < stuNum)
    {
        fread(&(ps[i]), sizeof(Stu), 1, fp);
        i++;
    }
    // fread(ps, sizeof(Stu), stuNum, fp);

    fclose(fp);
}

void menu()
{
    printf("\n\t***The linked stack, namely a linked list without head****\n");
    printf("\t*     1 Choose a student & Push                          *\n");
    printf("\t*     2 Pop a student from the stack                     *\n");
    printf("\t*     3 Read the top element of the stack and print      *\n");
    printf("\t*     4 Show all the students in the stack               *\n");
    printf("\t*     0 Save & Exit                                      *\n");
    printf("\t**********************************************************\n");
    printf("\tPlease select a menu item:");
}

/*  Check whether the file stu3-1.dat exist in the current directory.
    If it exists, the data will be read from it to construct a linked stack.
*/
void init(LinkedStack &linkedStack)
{
    FILE *fp;
    Stu stmp;
    LSNode *p, *rear=NULL;

    // 先设置链式栈的top指针为空，表示链式栈为空 
    linkedStack.top = NULL;
    
    // 打开文件
    if((fp = fopen("stu3-1.dat","rb"))==NULL)
        return; 
    
    //开始读文件
     fread(&stmp, sizeof(Stu), 1, fp);
     
     while(!feof(fp))
     {
        // 开辟一个结点空间
        p = (LSNode *)malloc(sizeof(LSNode));

        // 构造结点
        p->data = stmp;
        p->next = NULL;

        // 为了保证恢复出来的链表结点顺序和当初存入的结点顺序保持一致
        // 将构造好的结点从尾部插入单向链表
        if(NULL == linkedStack.top)    // 如果插入的是第一个结点
        {
            rear = p;
            linkedStack.top = p;
        }
        else                // 如果插入的不是第一个结点
        {
            rear->next = p;
            rear = p;
        }

        // 再读一个学生的数据
        fread(&stmp, sizeof(Stu), 1, fp);
     }
         
     // 关闭文件
    fclose(fp);
}

/* 获取一个学生的信息 */
Stu getAStudent()
{
    // 生成一个[0, stuNum-1]的随机数
    int r = rand() % stuNum;
    return ps[r];
}

/* 进栈一个学生 */
void push(LinkedStack &linkedStack, Stu e)    // 调用过程中linkedStack要被改变，因此linkedStack需使用引用参数
{
    LSNode *p;

    // 开辟一个结点空间
    // 构造结点
    // 进栈（新结点插入到链表的表头）
    p=(LSNode*)malloc(sizeof(LSNode));
    if(p==NULL){
        return;
    }
    p->data=e;
    p->next=linkedStack.top;
    linkedStack.top=p;
    printf("%s has been pushed successfully!\n", p->data.name);
}

/* 出栈一个学生 */
int pop(LinkedStack &linkedStack, Stu &e)    // 出栈后linkedStack改变了，e要带回出栈的元素，因此都需用引用参数
{
    LSNode *p;
    if(linkedStack.top==NULL){
        return 0;
    }
    p=linkedStack.top;
    e=p->data;
    linkedStack.top=p->next;
    free(p);
    // 如果栈不为空
    // p先指向栈顶结点
    // 取栈顶结点的值给e（由于e是引用参数，因此可以将该值传回到主函数）
    // 更改栈顶指针的指向，释放出栈元素（原栈顶元素）的空间
    // 出栈成功，返回1
    // 出栈不成功，返回0
    return 1;
}

/* 读取栈顶学生（和出栈函数pop()非常相似，只不过不用改变栈顶而已，所以linkedStack不需要使用引用参数） */
int readTop(LinkedStack linkedStack, Stu &e)    // 调用过程中e要带回栈顶元素，因此e需用引用参数
{
    // 栈不为空，才有栈顶
    // 读取栈顶成功，返回1
    // 读取栈顶失败，返回0
    if(linkedStack.top==NULL){
        return 0;
    }
    e=linkedStack.top->data;
    return 1;
}

/* 显示栈中所有学生的信息 */
void showStack(LinkedStack linkedStack)
{
    LSNode *p;

    // 先让p指向栈顶的学生结点
    p = linkedStack.top;
    
    if(NULL != linkedStack.top)
    {
        printf("The information of all students from top to bottom in the linked stack is as follows!\n");
        printf("-----------------------------------------------------------------\n");
        printf("%9s%15s%19s%9s%10s\n", "Remark", "StuID    ", "Name", "Gender", "Score");
        printf("-----------------------------------------------------------------\n");
        while(NULL != p)
        {
            int nameLen = strlen(p->data.name);
            // 每输出1个汉字，会占2个英文字符的位置，但是UTF8编码为3Bytes
            // 因此每多输出一个汉字，前面会少输出一个空格，应补足才能对齐。
            // 先统计字符串中汉字的个数chineseCount
            int chineseCount = 0, j;
            for (j = 0; j < nameLen; j++)
            {
                if ((unsigned int)(p->data.name[j]) > 128)
                {
                    chineseCount++;
                }
            }
            chineseCount /= 3;

            if (p == linkedStack.top && NULL == p->next)
            {
                printf("%9s%15s", "Top/Bottom", p->data.stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");
                
                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            else if (p == linkedStack.top)
            {
                printf("%9s%15s", "Top", p->data.stuId);
                
                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            else if (NULL == p->next)
            {
                printf("%9s%15s", "Bottom", p->data.stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            else
            {
                printf("%9s%15s", " ", p->data.stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            p = p->next;
        }
        printf("-----------------------------------------------------------------\n");
    }
    else
        printf("The stack is empty!\n");
}

/* 保存所有学生的信息到文件 */
void save(LinkedStack linkedStack)
{
    FILE *fp;
    LSNode *p;

    // 打开文件
    if((fp = fopen("stu3-1.dat", "wb"))==NULL)
    {
        printf("Cannot open the data file, failed to save the student information!\n");
        exit(-1);
    }

    // 开始写文件
    p = linkedStack.top;

    while(p!=NULL)
    {
        fwrite(&(p->data), sizeof(Stu), 1, fp);
        p=p->next;
    }

    // 关闭文件
    fclose(fp);

    printf("All data in the linked stack has been written to the file successfully!\n");
}

int main()
{
    int choice=-1, status, seed;
    char c;
    Stu e;
    LinkedStack stack;

    system("chcp 65001");  // 设置window控制台（CMD或命令行窗口）为UTF-8格式

    // 获取备选的学生数据（在ps所指空间中，stuNum为空间单元数，即人数） 
    loadAllStudent();

    // 输入随机种子（插入时，需随机选取学生数据）
    printf("Please enter a random seed:");
    scanf("%d", &seed);
    srand(seed);

    init(stack);
    
    while(1)
    {
        menu();
        scanf("%d", &choice);
        
        switch(choice)
        {
            case 1:    
                e = getAStudent();
                push(stack, e);
                break;
            case 2:    
                status = pop(stack, e);
                if(1==status)
                {
                    printf("The information of the unstack student is as follows:\n");
                    printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);    
                }
                else
                    printf("The current stack is empty, no elements can be popped from the stack!\n");
                break;
            case 3:    
                status = readTop(stack, e);
                if(1==status)
                {
                    printf("The top student's information is as follows:\n");
                    printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);        
                }
                else
                    printf("The current stack is empty, no top element!\n");
                break;
            case 4:    
                showStack(stack);
                break;    
            case 0:    
                save(stack);
                exit(0);
                break;    
            default:
                // If the user enters an alphabetic menu item instead of an integer, 
                // the buffer needs to be emptied
                while ((c = getchar()) != '\n' && c != EOF);
                printf("\tThe menu item you entered does not exist, please select it again!\n");
        }
        choice = -1;
    }
    return 0;
}






