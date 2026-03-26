#define _CRT_SECURE_NO_WARNINGS
// Exp2-2_CircularSeqQueue_FixedSize

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STU_NUM_MAX 20            // 数组的初始长度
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

// 固定长度的循环顺序队列结构体
typedef struct 
{
    Stu data[STU_NUM_MAX];    // 存放学生信息的数组，数组大小不能扩充
    int front;            // 指示队头元素的位置
    int rear;            // 指示队尾元素的位置
} CircularSeqQueue;

Stu *ps;
int stuNum;

// Get alternative all students' data
void loadAllStudent()
{
    FILE *fp;
    int i = 0;

    if ((fp = fopen("allStu.dat", "rb")) == NULL)
    {
        printf("Cannot open the data file, failed to save the student information!");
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
    printf("\n\t***Fixed-length Circular Sequence Queue(Space cannot be expanded)***\n");
    printf("\t*     1 Choose a student to be placed in the queue                 *\n");
    printf("\t*     2 Take a student out of the queue                            *\n");
    printf("\t*     3 Read the front and rear elements of the queue              *\n");
    printf("\t*     4 Show all the students in the queue                         *\n");
    printf("\t*     0 Save & Exit                                                *\n");
    printf("\t********************************************************************\n");
    printf("\tPlease select a menu item:");
}

/*  Check whether the file stu2-2.dat exist in the current directory.
    If it exists, the data will be read from it to construct a Circular Sequence Queue.
*/
void init(CircularSeqQueue &csq)
{
    FILE *fp;
    Stu stmp;
    int i;

    // 设置顺序队列的队头和队尾同时为0，表示队列为空
    // 注意：这样设置的话，进队时最好先进后加csq.rear；出队时最好先出后加csq.front；
    // csq.front始终指示队头元素，csq.rear始终指示队尾元素后面那个空的单元
    csq.front = csq.rear = 0;

    // 打开文件
    if((fp=fopen("stu2-2.dat", "rb"))==NULL)
        return; 

    // 开始读文件
    i=0;
    fread(&stmp, sizeof(Stu), 1, fp);    // 先尝试着读第一个学生

    while(!feof(fp))            // 检测文件尚未结束，则说明读到了一个学生
    {
        if(i < STU_NUM_MAX-1)    // 队列中最多只能存放STU_NUM_MAX-1个元素
        {
            csq.data[i] = stmp;    // 将读到的学生stmp复制到顺序队列中data数组的i号单元
            
            fread(&stmp, sizeof(Stu), 1, fp);    // 从文件读下一个学生的同时，执行i++
            i++;
        }
        else
        {
            printf("The queue is full and the element cannot be further queued!\n");
            break;
        }
    }

    csq.rear = i;        // 此时队尾元素在i-1号单元，所以队尾“指针”直接设置为i

    fclose(fp);
}

/* 获取一个学生的信息 */
Stu getAStudent()
{
    // 生成一个[0, stuNum-1]的随机数
    int r = rand() % stuNum;
    return ps[r];
}

/* 进队一个学生e到顺序队列csq中 */
int inQueue(CircularSeqQueue &csq, Stu e)
{
    // 如果数组中尚有空闲空间，则可以直接进队;
    // 进队成功，返回1
    // 如果数组中已满，进队失败，则返回0
    if((csq.rear+1)% STU_NUM_MAX == csq.front){ //队满了
        return 0;
    }
    else{
        csq.data[csq.rear]=e;
        csq.rear=(csq.rear+1) % STU_NUM_MAX;
        return 1; 
    }
}

/* 从顺序队列中出队一个学生 */
int outQueue(CircularSeqQueue &csq, Stu &e)
{
    // 队列不为空，才有元素可以出队
    // 出队列成功，返回1
    // 出队列失败，返回0
    if(csq.rear==csq.front){
        return NULL;
    }
    e=csq.data[csq.rear];
    csq.front=(csq.front+1) % STU_NUM_MAX;
    



}

/* 读取队头和队尾学生的信息 */
int readFrontRear(CircularSeqQueue csq, Stu &ef, Stu &er)
{
    // 队列不为空，才有队头和队尾元素
    // csq.rear始终指向队尾元素后面的空单元，所以其前面那个单元才是队尾元素
    // 成功获取队头元素，返回1
    // 获取队头元素失败，返回0
    

}

// 获取字符串中中文字符的个数
int getNumOfChineseChar(char *str)
{
    int nameLen = strlen(str);
    // 每输出1个汉字，会占2个英文字符的位置，但是UTF8编码为3Bytes
    // 因此每多输出一个汉字，前面会少输出一个空格，应补足才能对齐。
    // 先统计字符串中汉字的个数chineseCount
    int chineseCount = 0, j;
    for (j = 0; j < nameLen; j++)
    {
        if ((unsigned int)(str[j]) > 128)
        {
            chineseCount++;
        }
    }
    chineseCount /= 3;  // 每个汉字的UTF-8编码为3个字节

    return chineseCount;
}

/* 显示所有学生的信息 */
void showQueue(CircularSeqQueue csq)
{
    int i;

    if(csq.front != csq.rear)
    {
        printf("The number of cells in the circular sequence queue is %d, and the number of elements in the current circular sequence queue is %d.\n", STU_NUM_MAX, (csq.rear-csq.front+STU_NUM_MAX)%STU_NUM_MAX);
        printf("The information of all students from front to rear in the circular sequence queue is as follows!\n");
        printf("-----------------------------------------------------------------\n");
        printf("%9s%15s%19s%9s%10s\n", "Remark", "StuID    ", "Name", "Gender", "Score");
        printf("-----------------------------------------------------------------\n");
        // 分两种情况讨论
        if(csq.front < csq.rear)
        {
            for(i=csq.front; i<csq.rear; i++)
            {
                int j, chineseCount = getNumOfChineseChar(csq.data[i].name);
                
                if (i == csq.front && i == csq.rear - 1)
                {
                    printf("%9s%15s", "Front/Rear", csq.data[i].stuId);
                    for (j = 0; j < chineseCount; j++)
                        printf(" ");
                    printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                }
                else if (i == csq.rear - 1)
                {
                    printf("%9s%15s", "Rear", csq.data[i].stuId);
                    for (j = 0; j < chineseCount; j++)
                        printf(" ");
                    printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                }
                else if (i == csq.front)
                {
                    printf("%9s%15s", "Front", csq.data[i].stuId);
                    for (j = 0; j < chineseCount; j++)
                        printf(" ");
                    printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                }
                else
                {
                    printf("%9s%15s", " ", csq.data[i].stuId);
                    for (j = 0; j < chineseCount; j++)
                        printf(" ");
                    printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                }
            }
        }
        else
        {
            if((csq.front+1)% STU_NUM_MAX == csq.rear)            // 队列中只有一个元素时
            {
                i = csq.front;
                int j, chineseCount = getNumOfChineseChar(csq.data[i].name);

                printf("%9s%15s", "Front/Rear", csq.data[i].stuId);
                for (j = 0; j < chineseCount; j++)
                    printf(" ");
                printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
            }
            else                                // 队列中不止一个元素时
            {
                for(i=csq.front; i<STU_NUM_MAX; i++)        // 输出队头到STU_NUM_MAX-1号单元
                {
                    int j, chineseCount = getNumOfChineseChar(csq.data[i].name);

                    if (i == csq.front)
                    {
                        printf("%9s%15s", "Front", csq.data[i].stuId);
                        for (j = 0; j < chineseCount; j++)
                            printf(" ");
                        printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                    }
                    else
                    {
                        printf("%9s%15s", " ", csq.data[i].stuId);
                        for (j = 0; j < chineseCount; j++)
                            printf(" ");
                        printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                    }
                }

                for(i=0; i<csq.rear; i++)        // 输出0号单元到队尾
                {
                    int j, chineseCount = getNumOfChineseChar(csq.data[i].name);

                    if (i == csq.rear - 1)
                    {
                        printf("%9s%15s", "Rear", csq.data[i].stuId);
                        for (j = 0; j < chineseCount; j++)
                            printf(" ");
                        printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                    }
                    else
                    {
                        printf("%9s%15s", " ", csq.data[i].stuId);
                        for (j = 0; j < chineseCount; j++)
                            printf(" ");
                        printf("%19s%7c%12.1f\n", csq.data[i].name, csq.data[i].gender, csq.data[i].score);
                    }
                }            
            }
        }
        printf("-----------------------------------------------------------------\n");
    }
    else
        printf("The queue is empty!\n");

}

/* 保存所有学生的信息到文件 */
void save(CircularSeqQueue csq)
{
    FILE *fp;
    int i;

    // 打开文件
    if((fp=fopen("stu2-2.dat", "wb"))==NULL)
    {
        printf("Cannot open the data file, failed to save the student information!\n");
        exit(-1);
    }

    // 开始写文件（分三种情况讨论）
    if(csq.front < csq.rear)
    {
        for(i=csq.front; i<csq.rear; i++)
            fwrite(&(csq.data[i]), sizeof(Stu), 1, fp);
    }
    else if(csq.front > csq.rear)
    {
        for(i=csq.front; i<STU_NUM_MAX; i++)        // 将队头到MAX-1号单元的元素写到文件
            fwrite(&(csq.data[i]), sizeof(Stu), 1, fp);

        for(i=0; i<csq.rear; i++)        // 将0号单元到队尾的元素写到文件
            fwrite(&(csq.data[i]), sizeof(Stu), 1, fp);
    }
    else
        system("del stu.dat");            // 队列为空，直接删除数据文件

    // 关闭文件
    fclose(fp);

    printf("All data in the circular sequence queue has been written to the file successfully!\n");
}

int main()
{
    int choice=-1, status, seed;
    char c;
    Stu e, eFront, eRear;
    CircularSeqQueue csq;    // 定义循环顺序队列csq

    system("chcp 65001");    // 设置window控制台（CMD或命令行窗口）为UTF-8格式

    // 获取备选的学生数据（在ps所指空间中，stuNum为空间单元数，即人数） 
    loadAllStudent();

    // 输入随机种子（插入时，需随机选取学生数据）
    printf("Please enter a random seed:");
    scanf("%d", &seed);
    srand(seed);

    init(csq);    // 在init()函数中为其成员s开辟空间，并设置数组元素个数为0

    while(1)
    {
        menu();
        scanf("%d", &choice);
        
        switch(choice)
        {
        case 1:
            e = getAStudent();
            status = inQueue(csq, e);
            if(1==status)
                printf("%s has been placed into the queue successfully!\n", e.name);
            else
                printf("The circular sequence queue is full, no element can be further queued!\n");
            break;
        case 2:
            status = outQueue(csq, e);
            if(1==status)
            {
                printf("The information of the student out of the queue is as follows:\n");
                printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);
            }
            else
                printf("The current queue is empty, no elements can exit from the queue!\n");
            break;
        case 3:
            status = readFrontRear(csq, eFront, eRear);
            if(1==status)
            {
                printf("The information of student in the front of the queue is as follows:\n");
                printf("%15s%19s%7c%7.1f\n", eFront.stuId, eFront.name, eFront.gender, eFront.score);
                printf("The information of student in the rear of the queue is as follows:\n");
                printf("%15s%19s%7c%7.1f\n", eRear.stuId, eRear.name, eRear.gender, eRear.score);
            }
            else
                printf("The current queue is empty, no front and rear element!\n");
            break;
        case 4:
            showQueue(csq);
            break;    
        case 0:
            save(csq);
            exit(0);
            break;    
        default:
            // If the user enters an alphabetic menu item instead of an integer, 
            // the buffer needs to be emptied
            while ((c = getchar()) != '\n' && c != EOF);
            printf("\tThe menu item you entered does not exist, please select it again!\n");
        }
        choice=-1;
    }
    return 0;
}
