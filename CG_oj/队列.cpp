#define _CRT_SECURE_NO_WARNINGS
// Exp2-1_LinkedQueue_NoHead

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

// 链式队列结点的结构体
typedef struct LinkedQueueNode
{
    Stu data;                        // 当前结点中存储的学生数据
    struct LinkedQueueNode *next;    // 下一个结点的地址
} LQNode;

// 链式队列的结构体
typedef struct 
{
    LQNode *front;        // 队头指针（相当于无头结点单链表的头指针）
    LQNode *rear;        // 队尾指针
} LinkedQueue;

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
    printf("\n\t***The linked queue, namely a linked list without head****\n");
    printf("\t*     1 Choose a student to be placed in the queue       *\n");
    printf("\t*     2 Take a student out of the queue                  *\n");
    printf("\t*     3 Read the front and rear elements of the queue    *\n");
    printf("\t*     4 Show all the students in the queue               *\n");
    printf("\t*     0 Save & Exit                                      *\n");
    printf("\t**********************************************************\n");
    printf("\tPlease select a menu item:");
}

/*  Check whether the file stu2-1.dat exist in the current directory.
    If it exists, the data will be read from it to construct a linked queue.
*/
void init(LinkedQueue &linkedQueue)
{
    FILE *fp;
    Stu stmp;
    LQNode *p;

    // 先设置链式队列linkedQueue的front和rear指针为空，表示链式队列为空 
    linkedQueue.front = linkedQueue.rear = NULL;

    // 打开文件
    if ((fp = fopen("stu2-1.dat", "rb")) == NULL)
        return;

    //开始读文件
    fread(&stmp, sizeof(Stu), 1, fp);

    while (!feof(fp))
    {
        // 开辟一个结点空间
        p = (LQNode *)malloc(sizeof(LQNode));

        // 构造结点
        p->data = stmp;
        p->next = NULL;

        // 为了保证恢复出来的链表结点顺序和当初存入的结点顺序保持一致
        // 将构造好的结点从尾部插入单向链表
        if (NULL == linkedQueue.front)    // 如果插入的是第一个结点，它既是队头也是队尾
        {
            linkedQueue.rear = p;
            linkedQueue.front = p;
        }
        else        // 如果插入的不是第一个结点，只是队尾
        {
            linkedQueue.rear->next = p;
            linkedQueue.rear = p;
        }

        // 再读一个学生的数据
        fread(&stmp, sizeof(Stu), 1, fp);
    }

    fclose(fp);
}

/* 获取一个学生的信息 */
Stu getAStudent()
{
    // 生成一个[0, stuNum-1]的随机数
    int r = rand() % stuNum;
    return ps[r];
}

/* 进队一个学生 */
void inQueue(LinkedQueue &linkedQueue, Stu e)    // 调用过程中LQ要被改变，因此LQ需使用引用参数
{
    LQNode *p;
    // 开辟一个结点空间、构造结点、进队
    // 如果进队的是第一个结点，既是队头，也是队尾    
    p=(LQNode*)malloc(sizeof(LQNode));
    p->data=e;
    p->next=NULL;
    if(linkedQueue.rear=NULL){   //下一个为空，代表是空的队列
        linkedQueue.rear=p;//当然后指针为p
        linkedQueue.front=p;//前指针为p
    }
    else{
        linkedQueue.rear->next=p;
        linkedQueue.rear=p;
    }

    printf("%s has been placed into the queue successfully!\n", e.name);
}

/* 出队一个学生，出队后linkedQueue改变了，e要带回出队的元素，因此都需用引用参数 */
int outQueue(LinkedQueue &linkedQueue, Stu &e)    
{
    LQNode *p;

    if(NULL != linkedQueue.front)    // 如果队列不为空
    {
        // p先指向队头结点
        // 取队头结点的值给e（由于e是引用参数，因此可以将该值传回到主函数）
        // 更改队头指针的指向，释放出队列元素（原队头元素）的空间
        p=linkedQueue.front;
        e=linkedQueue.front->data;
        linkedQueue.front=p->next;
        if(linkedQueue.front==NULL){
            linkedQueue.rear=NULL;
        }
        free(p);
        return 1;            // 出队成功，返回1
    }
    else
        return 0;                    // 出队不成功，返回0

}

/* 读取队头和队尾学生（不用改变队头和队尾指针，所以LQ不需要使用引用参数） */
int readFrontRear(LinkedQueue linkedQueue, Stu &ef, Stu &er)    // 调用过程中LQ不会被改变，e要带回队头元素，因此e需用引用参数
{
    if(NULL != linkedQueue.front)    // 如果队列不为空
    {
        // 分别读取队头和队尾结点的值给ef和er（由于ef和er是引用参数，因此可将值传回到主函数）
        ef=linkedQueue.front->data;
        er=linkedQueue.rear->data;
        return 1;                    // 读取队头和队尾成功，返回1
    }
    else
        return 0;                    // 队列为空，读取队头和队尾不成功，返回0
}

/* 显示队中所有学生的信息 */
void showQueue(LinkedQueue linkedQueue)
{
    LQNode *p;

    // 先让p指向队头的学生结点
    p = linkedQueue.front;
    
    if(NULL != linkedQueue.front)
    {
        printf("The information of all students from front to rear in the linked queue is as follows!\n");
        printf("-----------------------------------------------------------------\n");
        printf("%9s%15s%19s%9s%10s\n", "Remark", "StuID    ", "Name", "Gender", "Score");
        printf("-----------------------------------------------------------------\n");
        while (NULL != p)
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
            chineseCount /= 3;  // 每个汉字的UTF-8编码为3个字节

            if (p == linkedQueue.front && p == linkedQueue.rear)
            {
                printf("%9s%15s", "Front/Rear", p->data.stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            else if (p == linkedQueue.front)
            {
                printf("%9s%15s", "Front", p->data.stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", p->data.name, p->data.gender, p->data.score);
            }
            else if (p == linkedQueue.rear)
            {
                printf("%9s%15s", "Rear", p->data.stuId);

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
        printf("The queue is empty!\n");
}

/* 保存所有学生的信息到文件 */
void save(LinkedQueue linkedQueue)
{
    FILE *fp;
    LQNode *p;

    // 打开文件
    if((fp=fopen("stu2-1.dat", "wb"))==NULL)
    {
        printf("Cannot open the data file, failed to save the student information!\n");
        exit(-1);
    }

    // 开始写文件
    p = linkedQueue.front;

    while(p != NULL)
    {
        fwrite(&(p->data), sizeof(Stu), 1, fp);
        p=p->next;
    }

    // 关闭文件
    fclose(fp);

    printf("All data in the linked queue has been written to the file successfully!\n");
}

int main()
{
    int choice = -1, status, seed;
    char c;
    Stu e, eFront, eRear;
    LinkedQueue queue;
    
    system("chcp 65001");  // 设置window控制台（CMD或命令行窗口）为UTF-8格式


    // 获取备选的学生数据（在ps所指空间中，stuNum为空间单元数，即人数） 
    loadAllStudent();

    // 输入随机种子（插入时，需随机选取学生数据）
    printf("Please enter a random seed:");
    scanf("%d", &seed);
    srand(seed);

    init(queue);
    
    while(1)
    {
        menu();
        scanf("%d", &choice);
        
        switch(choice)
        {
            case 1:    
                e = getAStudent();
                inQueue(queue, e);
                break;
            case 2:    
                status = outQueue(queue, e);
                if(1==status)
                {
                    printf("The information of the student out of the queue is as follows:\n");
                    printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);
                }
                else
                    printf("The current queue is empty, no elements can exit from the queue!\n");
                break;
            case 3:    
                status = readFrontRear(queue, eFront, eRear);
                if(1==status)
                {
                    printf("The information of student in the front of the queue is as follows:\n");
                    printf("%15s%19s%7c%7.1f\n", eFront.stuId, eFront.name, eFront.gender, eFront.score);
                    printf("The information of student in the rear of the queue is as follows: \n");
                    printf("%15s%19s%7c%7.1f\n", eRear.stuId, eRear.name, eRear.gender, eRear.score);
                }
                else
                    printf("The current queue is empty, no front and rear element!\n");
                break;
            case 4:    
                showQueue(queue);
                break;    
            case 0:    
                save(queue);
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