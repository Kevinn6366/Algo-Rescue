#define _CRT_SECURE_NO_WARNINGS
// Exp3-2_SeqStack_Expandable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STACK_INIT_LENGTH 4    
#define STACK_INCREMENT 3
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

// 动态顺序栈结构体
typedef struct 
{
    Stu *base;            // 存放学生的动态数组的起始地址，数组大小可以扩充，因此称其为“动态”
    int stackSize;        // 当前顺序栈中数组单元的个数
    int top;            // 栈顶元素的下标
} SeqStack;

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
    printf("\n\t****Expandable Sequence Stack(Space can be expanded dynamically)****\n");
    printf("\t*       1 Choose a student & Push                                  *\n");
    printf("\t*       2 Pop a student from the stack                             *\n");
    printf("\t*       3 Read the top element of the stack and print              *\n");
    printf("\t*       4 Show all the students in the stack                       *\n");
    printf("\t*       0 Save the data and Exit the program                       *\n");
    printf("\t********************************************************************\n");
    printf("\tPlease select a menu item:\n");
}

/*  Check whether the file stu3-2.dat exist in the current directory.
    If it exists, the data will be read from it to construct a sequence stack. */
void init(SeqStack &seqStack)
{
    FILE *fp;
    Stu stmp;
    int i;

    seqStack.base = (Stu *)malloc(sizeof(Stu)*STACK_INIT_LENGTH);

    seqStack.stackSize = STACK_INIT_LENGTH;

    seqStack.top = -1;

    if ((fp = fopen("stu3-2.dat", "rb")) == NULL)
        return;

    i = 0;
    fread(&stmp, sizeof(Stu), 1, fp);

    while (!feof(fp))
    {
        if (i >= seqStack.stackSize)
        {
            seqStack.base = (Stu *)realloc(seqStack.base, (seqStack.stackSize + STACK_INCREMENT) * sizeof(Stu));
            seqStack.stackSize = seqStack.stackSize + STACK_INCREMENT;
        }

        seqStack.base[i++] = stmp;
        fread(&stmp, sizeof(Stu), 1, fp);
    }

    seqStack.top = i - 1;
    fclose(fp);
}

/* Get information about a student */
Stu getAStudent()
{
    // 生成一个[0, stuNum-1]的随机数
    int r = rand() % stuNum;
    return ps[r];
}

int push(SeqStack &seqStack, Stu e)
{
    char choice, c;

    if(seqStack.top < seqStack.stackSize-1)
    {
        

        return 1;
    }

    // fflush(stdin);
    while ((c = getchar()) != '\n' && c != EOF);
    printf("The array space of the current sequence stack is full. Do you need to expand the space?(Press Y or y to expand, press any key to cancel the expansion)\n");
    choice = getchar();

    if('Y'==choice || 'y'==choice)
    {
        

        return 1;
    }
    else
        return 0;
}

/* Pop a student */
int pop(SeqStack &seqStack, Stu &e)
{
    // 顺序栈中元素个数大于0，才有元素可以出栈;
    // 出栈成功返回1，出栈失败返回0
    
    
}

/* Read the information of the student at the top of the stack */
int readTop(SeqStack &seqStack, Stu &e)
{
    // 顺序栈中元素个数大于0，才存在栈顶元素
    // 读取栈顶成功返回1，读取栈顶失败返回0
    

}

/* Display information about all students in the stack */
void showStack(SeqStack seqStack)
{
    int i;

    if(seqStack.top >= 0)
    {
        printf("The number of cells in the sequence stack is %d, and the number of elements in the current sequence stack is %d.\n", seqStack.stackSize, seqStack.top+1);
        printf("The information of all students from top to bottom in the linked stack is as follows!\n");
        printf("-----------------------------------------------------------------\n");
        printf("%9s%15s%19s%9s%10s\n", "Remark", "StuID    ", "Name", "Gender", "Score");
        printf("-----------------------------------------------------------------\n");
        for (i = seqStack.top; i >= 0; i--)
        {
            int nameLen = strlen(seqStack.base[i].name);
            // 每输出1个汉字，会占2个英文字符的位置，但是UTF8编码为3Bytes
            // 因此每多输出一个汉字，前面会少输出一个空格，应补足才能对齐。
            // 先统计字符串中汉字的个数chineseCount
            int chineseCount = 0, j;
            for (j = 0; j < nameLen; j++)
            {
                if ((unsigned int)(seqStack.base[i].name[j]) > 128)
                {
                    chineseCount++;
                }
            }
            chineseCount /= 3;

            if (0 == seqStack.top && 0 == i)
            {
                printf("%9s%15s", "Top/Bottom", seqStack.base[i].stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", seqStack.base[i].name, seqStack.base[i].gender, seqStack.base[i].score);
            }
            else if (0 == i)
            {
                printf("%9s%15s", "Bottom", seqStack.base[i].stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", seqStack.base[i].name, seqStack.base[i].gender, seqStack.base[i].score);
            }
            else if (i == seqStack.top)
            {
                printf("%9s%15s", "Top", seqStack.base[i].stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");
                
                printf("%19s%7c%12.1f\n", seqStack.base[i].name, seqStack.base[i].gender, seqStack.base[i].score);
            }
            else
            {
                printf("%9s%15s", " ", seqStack.base[i].stuId);

                for (j = 0; j < chineseCount; j++)
                    printf(" ");

                printf("%19s%7c%12.1f\n", seqStack.base[i].name, seqStack.base[i].gender, seqStack.base[i].score);
            }
        }
        printf("-----------------------------------------------------------------\n");
    }
    else
        printf("The stack is empty!\n");
}

/* 保存所有学生的信息到文件 */
void save(SeqStack seqStack)
{
    FILE *fp;
    int i;

    // 打开文件
    if((fp = fopen("stu3-2.dat", "wb"))==NULL)
    {
        printf("Cannot open the data file, failed to save the student information!\n");
        exit(-1);
    }

    for(i=0; i<=seqStack.top; i++)
    {
        fwrite(&(seqStack.base[i]), sizeof(Stu), 1, fp);
    }

    fclose(fp);

    printf("All data in the sequence stack has been written to the file successfully!\n");
}

int main()
{
    int choice=-1, status, seed;
    char c;
    Stu e;
    SeqStack seqStack;    // 定义顺序栈seqStack
    
    system("chcp 65001");  // 设置window控制台（CMD或命令行窗口）为UTF-8格式

    // 获取备选的学生数据（在ps所指空间中，stuNum为空间单元数，即人数） 
    loadAllStudent();

    // 输入随机种子（插入时，需随机选取学生数据）
    printf("Please enter a random seed:");
    scanf("%d", &seed);
    srand(seed);

    init(seqStack);    // 在init()函数中为其成员base开辟空间，并设置数组元素个数为0

    while(1)
    {
        menu();
        scanf("%d", &choice);
        
        switch(choice)
        {
        case 1:
            e = getAStudent();
            status = push(seqStack, e);
            if(1 == status)
                printf("%s push successfully!\n", e.name);
            else
                printf("%s push unsuccessfully!\n", e.name);
            break;
        case 2:
            status = pop(seqStack, e);
            if(1 == status)
            {
                printf("The information of the unstack student is as follows:\n");
                printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);
            }
            else
                printf("The current stack is empty, no elements can be popped from the stack!\n");
            break;
        case 3:
            status = readTop(seqStack, e);
            if(1 == status)
            {
                printf("The top student's information is as follows:\n");
                printf("%15s%19s%7c%7.1f\n", e.stuId, e.name, e.gender, e.score);
            }
            else
                printf("The current stack is empty, no top element!\n");
            break;
        case 4:
            showStack(seqStack);
            break;    
        case 0:
            save(seqStack);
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