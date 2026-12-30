/*
 * 项目名称：校园生活管家系统 · 零基础迭代版（初始版）
 * 适用教学：C语言分阶段迭代实训
 * 初始状态：可正常运行、无冗余功能
 * 迭代方式：分步完成空白函数
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// 登录校验使用的账号与密码（课程演示用）
#define LOGIN_ACCOUNT "2600350235"
#define LOGIN_PASSWORD "123456"

// 学生个人信息结构体
typedef struct
{
    char id[20];      // 学号
    char name[30];    // 姓名
    char gender[10];  // 性别
    char dorm[30];    // 宿舍
    char phone[20];   // 联系电话
} Student;

// 当前学生的个人信息与录入状态
Student g_student;
int g_hasStudent = 0;

// 课程表条目结构体
typedef struct
{
    int day;          // 星期：1-7
    char time[12];    // 上课时间
    char course[30];  // 课程名称
    char room[20];    // 上课地点
} ScheduleItem;

// 每周课表数据
static const ScheduleItem g_schedule[] = {
    {1, "08:00", "高等数学", "1教101"},
    {1, "10:00", "程序设计基础", "实验楼203"},
    {2, "08:00", "大学英语", "2教205"},
    {2, "14:00", "体育", "田径场"},
    {3, "10:00", "线性代数", "1教102"},
    {3, "16:00", "形势与政策", "3教301"},
    {4, "08:00", "高等数学", "1教101"},
    {4, "14:00", "计算机组成原理", "实验楼305"},
    {5, "10:00", "C语言程序设计", "实验楼203"}
};

static const int g_scheduleCount = (int)(sizeof(g_schedule) / sizeof(g_schedule[0]));

// 打卡统计数据
int g_signTotal = 0;          // 累计签到次数
int g_signStreak = 0;         // 连续签到天数
char g_lastSignDate[11] = ""; // 最近一次签到的日期

// 成绩记录结构体
typedef struct
{
    char id[20];     // 学号
    char name[30];   // 姓名
    float score;     // 成绩
} ScoreRecord;

// 班级成绩数组
ScoreRecord g_scores[50];
int g_scoreCount = 0;

// ====================== 第一阶段：基础框架======================
// 功能函数声明（所有模块预留空白接口，供后续迭代完善）
void showMainMenu();                  // 主菜单界面【函数架构知识点】
void menuSelect();                    // 菜单逻辑跳转，分支知识点

// 待迭代模块1：登录验证（字符串知识点）
int userLogin();                      

// 待迭代模块2：个人信息管理（结构体知识点）
void studentInfo();                   

// 待迭代模块3：校园作息查询（分支+循环知识点）
void scheduleSearch();                

// 待迭代模块4：每日打卡签到（循环计数知识点）
void dailySign();                     

// 待迭代模块5：班级成绩管理（数组+算法知识点）
void scoreManage();                   

// 待迭代模块6：答辩随机抽签（随机数算法知识点）
void defenseDraw();                   

// 待迭代模块7：文件数据读写（文件操作知识点）
void loadData();                      
void saveData();                      

// ====================== 主函数（程序入口）======================
int main()
{
    // 程序启动：加载本地文件数据（后续迭代完善）
    loadData();

    printf("========== 欢迎使用校园生活管家系统 ==========\n");
    
    // 系统登录校验：连续三次失败则退出
    if (userLogin() == 1)
    {
        // 登录成功，进入系统主循环
        while(1)
        {
            showMainMenu();
            menuSelect();
        }
    }
    else
    {
        printf("连续登录失败，程序退出！\n");
    }

    // 程序退出：保存数据至文件（后续迭代完善）
    saveData();
    return 0;
}

// ====================== 【已完成】模块1：模块化菜单系统（函数架构）======================
// 知识点：函数封装、模块化设计、程序整体架构
void showMainMenu()
{
    printf("\n============= 系统主菜单 =============\n");
    printf(" 1. 个人信息管理\n");
    printf(" 2. 校园作息查询\n");
    printf(" 3. 每日打卡签到\n");
    printf(" 4. 班级成绩管理（录入/统计/排序/查询）\n");
    printf(" 5. 答辩抽签排序\n");
    printf(" 0. 退出系统\n");
    printf("=====================================\n");
    printf("请输入功能编号：");
}

// 菜单功能跳转逻辑
void menuSelect()
{
    int choice;
    scanf("%d", &choice);
    switch (choice)
    {
        case 1: studentInfo(); break;
        case 2: scheduleSearch(); break;
        case 3: dailySign(); break;
        case 4: scoreManage(); break;
        case 5: defenseDraw(); break;
        case 0: 
            printf("系统退出中，数据已自动保存！\n");
            saveData();
            exit(0);
            break;
        default:
            printf("输入错误！请输入0-5的有效编号！\n");
            break;
    }
}

// ====================== 【待学生迭代1】登录验证（字符串知识点）======================
// 实训任务：掌握字符串输入、比较、长度判断
// 当前状态：空逻辑框架，学生自主编写账号密码校验功能
int userLogin()
{
    char account[32];
    char password[32];
    int i;

    printf("\n===== 用户登录 =====\n");
    for (i = 0; i < 3; i++)
    {
        printf("请输入账号：");
        if (scanf("%31s", account) != 1)
        {
            printf("输入无效，登录取消。\n");
            return 0;
        }
        printf("请输入密码：");
        if (scanf("%31s", password) != 1)
        {
            printf("输入无效，登录取消。\n");
            return 0;
        }
        if (strcmp(account, LOGIN_ACCOUNT) == 0 && strcmp(password, LOGIN_PASSWORD) == 0)
        {
            printf("登录成功！\n");
            return 1;
        }
        if (i < 2)
        {
            printf("账号或密码错误，还有 %d 次机会。\n", 2 - i);
        }
    }
    return 0;
}

// 录入学生个人信息
void inputStudentInfo()
{
    printf("请输入学号：");
    scanf("%19s", g_student.id);
    printf("请输入姓名：");
    scanf("%29s", g_student.name);
    printf("请输入性别：");
    scanf("%9s", g_student.gender);
    printf("请输入宿舍：");
    scanf("%29s", g_student.dorm);
    printf("请输入联系电话：");
    scanf("%19s", g_student.phone);
    g_hasStudent = 1;
    printf("个人信息录入成功！\n");
}

// 查看学生个人信息
void showStudentInfo()
{
    if (!g_hasStudent)
    {
        printf("尚未录入个人信息，请先选择录入。\n");
        return;
    }
    printf("\n----- 个人信息 -----\n");
    printf("学号：%s\n", g_student.id);
    printf("姓名：%s\n", g_student.name);
    printf("性别：%s\n", g_student.gender);
    printf("宿舍：%s\n", g_student.dorm);
    printf("联系电话：%s\n", g_student.phone);
}

// 修改学生个人信息
void modifyStudentInfo()
{
    if (!g_hasStudent)
    {
        printf("尚未录入个人信息，请先选择录入。\n");
        return;
    }
    printf("请重新输入要修改的个人信息：\n");
    printf("请输入学号：");
    scanf("%19s", g_student.id);
    printf("请输入姓名：");
    scanf("%29s", g_student.name);
    printf("请输入性别：");
    scanf("%9s", g_student.gender);
    printf("请输入宿舍：");
    scanf("%29s", g_student.dorm);
    printf("请输入联系电话：");
    scanf("%19s", g_student.phone);
    printf("个人信息修改成功！\n");
}

// ====================== 模块2：个人信息管理（结构体知识点）======================
// 实训任务：掌握结构体定义、成员赋值、信息增查改
void studentInfo()
{
    int choice;

    while (1)
    {
        printf("\n===== 个人信息管理 =====\n");
        printf(" 1. 录入个人信息\n");
        printf(" 2. 查看个人信息\n");
        printf(" 3. 修改个人信息\n");
        printf(" 0. 返回主菜单\n");
        printf("请输入功能编号：");
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
            {
            }
            printf("输入错误，请输入数字！\n");
            continue;
        }
        switch (choice)
        {
            case 1:
                inputStudentInfo();
                break;
            case 2:
                showStudentInfo();
                break;
            case 3:
                modifyStudentInfo();
                break;
            case 0:
                return;
            default:
                printf("输入错误，请输入0-3的有效编号！\n");
                break;
        }
    }
}

// ====================== 【待学生迭代3】校园作息查询（分支+循环知识点）======================
// 实训任务：练习if-else分支、for/while循环遍历匹配数据
void scheduleSearch()
{
    int day;
    int i;
    int found = 0;
    time_t now;
    struct tm *lt;
    const char *dayNames[] = {"", "星期一", "星期二", "星期三", "星期四", "星期五", "星期六", "星期日"};

    printf("\n===== 校园作息查询 =====\n");
    printf("请输入要查询的星期（1-7，0=今天）：");
    if (scanf("%d", &day) != 1)
    {
        while (getchar() != '\n')
        {
        }
        printf("输入错误，请输入数字！\n");
        return;
    }
    if (day == 0)
    {
        now = time(NULL);
        lt = localtime(&now);
        day = (lt->tm_wday == 0) ? 7 : lt->tm_wday;
    }
    if (day < 1 || day > 7)
    {
        printf("输入错误，请输入0-7之间的数字！\n");
        return;
    }
    printf("\n%s的课程安排：\n", dayNames[day]);
    for (i = 0; i < g_scheduleCount; i++)
    {
        if (g_schedule[i].day == day)
        {
            printf("  %s  %s  %s\n", g_schedule[i].time, g_schedule[i].course, g_schedule[i].room);
            found = 1;
        }
    }
    if (!found)
    {
        printf("  当天没有课程，好好休息。\n");
    }
}

// 获取当前日期，格式为 YYYY-MM-DD
static void getTodayString(char *buf, int size)
{
    time_t now = time(NULL);
    struct tm *lt = localtime(&now);

    if (lt != NULL)
    {
        strftime(buf, (size_t)size, "%Y-%m-%d", lt);
    }
    else if (size > 0)
    {
        buf[0] = '\0';
    }
}

// 判断上次签到日期是否为今天的前一天
static int isYesterday(const char *lastDate)
{
    struct tm prev;
    struct tm todayTm;
    time_t now = time(NULL);
    time_t prevTime;
    time_t todayTime;
    struct tm *lt;

    if (lastDate == NULL || lastDate[0] == '\0')
    {
        return 0;
    }
    memset(&prev, 0, sizeof(prev));
    if (sscanf(lastDate, "%d-%d-%d", &prev.tm_year, &prev.tm_mon, &prev.tm_mday) != 3)
    {
        return 0;
    }
    prev.tm_year -= 1900;
    prev.tm_mon -= 1;
    prev.tm_isdst = -1;
    prevTime = mktime(&prev);
    lt = localtime(&now);
    if (lt == NULL)
    {
        return 0;
    }
    todayTm = *lt;
    todayTm.tm_hour = 0;
    todayTm.tm_min = 0;
    todayTm.tm_sec = 0;
    todayTm.tm_isdst = -1;
    todayTime = mktime(&todayTm);
    if (prevTime == (time_t)-1 || todayTime == (time_t)-1)
    {
        return 0;
    }
    return difftime(todayTime, prevTime) == 86400.0;
}

// ====================== 模块4：每日打卡签到（循环计数知识点）======================
// 实训任务：掌握变量累加、循环统计、次数计数逻辑
void dailySign()
{
    char today[11];

    printf("\n===== 每日打卡签到 =====\n");
    getTodayString(today, sizeof(today));
    if (strcmp(today, g_lastSignDate) == 0)
    {
        printf("今天（%s）已经签到过了。\n", today);
        printf("累计签到 %d 次，连续签到 %d 天。\n", g_signTotal, g_signStreak);
        return;
    }
    if (isYesterday(g_lastSignDate))
    {
        g_signStreak++;
    }
    else
    {
        g_signStreak = 1;
    }
    g_signTotal++;
    strcpy(g_lastSignDate, today);
    printf("签到成功！今天是 %s\n", today);
    printf("连续签到 %d 天，累计签到 %d 次。\n", g_signStreak, g_signTotal);
    if (g_signStreak >= 7)
    {
        printf("已经连续签到 %d 天，继续保持！\n", g_signStreak);
    }
}

// 录入一条学生成绩
void inputScore()
{
    if (g_scoreCount >= 50)
    {
        printf("成绩记录已满，无法继续录入。\n");
        return;
    }
    printf("请输入学生学号：");
    scanf("%19s", g_scores[g_scoreCount].id);
    printf("请输入学生姓名：");
    scanf("%29s", g_scores[g_scoreCount].name);
    printf("请输入成绩：");
    if (scanf("%f", &g_scores[g_scoreCount].score) != 1)
    {
        while (getchar() != '\n')
        {
        }
        printf("成绩输入无效，本次录入取消。\n");
        return;
    }
    g_scoreCount++;
    printf("成绩录入成功！当前共有 %d 条记录。\n", g_scoreCount);
}

// 统计平均分与最高分
void showScoreStats()
{
    int i;
    float sum = 0.0f;
    float max;

    if (g_scoreCount == 0)
    {
        printf("暂无成绩数据，请先录入。\n");
        return;
    }
    max = g_scores[0].score;
    for (i = 0; i < g_scoreCount; i++)
    {
        sum += g_scores[i].score;
        if (g_scores[i].score > max)
        {
            max = g_scores[i].score;
        }
    }
    printf("\n----- 成绩统计 -----\n");
    printf("人数：%d\n", g_scoreCount);
    printf("平均分：%.2f\n", sum / g_scoreCount);
    printf("最高分：%.2f\n", max);
}

// 输出全部成绩
void showScores()
{
    int i;

    if (g_scoreCount == 0)
    {
        printf("暂无成绩数据，请先录入。\n");
        return;
    }
    printf("\n学号\t姓名\t成绩\n");
    for (i = 0; i < g_scoreCount; i++)
    {
        printf("%s\t%s\t%.2f\n", g_scores[i].id, g_scores[i].name, g_scores[i].score);
    }
}

// 按成绩从高到低冒泡排序
void sortScores()
{
    int i, j;
    ScoreRecord temp;

    if (g_scoreCount == 0)
    {
        printf("暂无成绩数据，请先录入。\n");
        return;
    }
    for (i = 0; i < g_scoreCount - 1; i++)
    {
        for (j = 0; j < g_scoreCount - 1 - i; j++)
        {
            if (g_scores[j].score < g_scores[j + 1].score)
            {
                temp = g_scores[j];
                g_scores[j] = g_scores[j + 1];
                g_scores[j + 1] = temp;
            }
        }
    }
    printf("成绩已按分数从高到低排序。\n");
}

// 按学号查询成绩
void queryScore()
{
    char id[20];
    int i;

    if (g_scoreCount == 0)
    {
        printf("暂无成绩数据，请先录入。\n");
        return;
    }
    printf("请输入要查询的学号：");
    scanf("%19s", id);
    for (i = 0; i < g_scoreCount; i++)
    {
        if (strcmp(g_scores[i].id, id) == 0)
        {
            printf("查询结果：学号 %s，姓名 %s，成绩 %.2f\n",
                   g_scores[i].id, g_scores[i].name, g_scores[i].score);
            return;
        }
    }
    printf("未找到学号为 %s 的成绩记录。\n", id);
}

// ====================== 模块5：班级成绩管理（数组+算法知识点）======================
// 实训任务：掌握数组存储、遍历、排序、查询基础算法
void scoreManage()
{
    int choice;

    while (1)
    {
        printf("\n===== 班级成绩管理 =====\n");
        printf(" 1. 录入成绩\n");
        printf(" 2. 统计平均分与最高分\n");
        printf(" 3. 按分数从高到低排序\n");
        printf(" 4. 按学号查询成绩\n");
        printf(" 5. 查看全部成绩\n");
        printf(" 0. 返回主菜单\n");
        printf("请输入功能编号：");
        if (scanf("%d", &choice) != 1)
        {
            while (getchar() != '\n')
            {
            }
            printf("输入错误，请输入数字！\n");
            continue;
        }
        switch (choice)
        {
            case 1:
                inputScore();
                break;
            case 2:
                showScoreStats();
                break;
            case 3:
                sortScores();
                showScores();
                break;
            case 4:
                queryScore();
                break;
            case 5:
                showScores();
                break;
            case 0:
                return;
            default:
                printf("输入错误，请输入0-5的有效编号！\n");
                break;
        }
    }
}

// ====================== 模块6：答辩抽签排序（随机数算法知识点）======================
// 实训任务：掌握随机数种子生成、数组乱序算法
void defenseDraw()
{
    const char *fallbackNames[] = {"张三", "李四", "王五", "赵六", "钱七", "孙八"};
    const char *names[50];
    int count;
    int i;
    int j;
    const char *temp;

    printf("\n===== 答辩抽签排序 =====\n");
    if (g_scoreCount > 0)
    {
        count = g_scoreCount;
        for (i = 0; i < count; i++)
        {
            names[i] = g_scores[i].name;
        }
    }
    else
    {
        count = (int)(sizeof(fallbackNames) / sizeof(fallbackNames[0]));
        for (i = 0; i < count; i++)
        {
            names[i] = fallbackNames[i];
        }
        printf("未找到成绩名单，使用默认演示名单（%d 人）。\n", count);
    }
    srand((unsigned int)time(NULL));
    for (i = count - 1; i > 0; i--)
    {
        j = rand() % (i + 1);
        temp = names[i];
        names[i] = names[j];
        names[j] = temp;
    }
    printf("本次答辩抽签顺序：\n");
    for (i = 0; i < count; i++)
    {
        printf("%2d. %s\n", i + 1, names[i]);
    }
}

// ====================== 【待学生迭代7】文件读写（文件操作知识点）======================
// 实训任务：掌握文件打开、关闭、读写、数据持久化
void loadData()
{
    FILE *fp = fopen("data.txt", "r");
    int i;

    if (fp == NULL)
    {
        return;
    }
    if (fscanf(fp, "%d", &g_hasStudent) != 1)
    {
        fclose(fp);
        return;
    }
    if (g_hasStudent)
    {
        if (fscanf(fp, "%19s %29s %9s %29s %19s",
                   g_student.id, g_student.name, g_student.gender,
                   g_student.dorm, g_student.phone) != 5)
        {
            g_hasStudent = 0;
            fclose(fp);
            return;
        }
    }
    if (fscanf(fp, "%d %d", &g_signTotal, &g_signStreak) != 2)
    {
        g_signTotal = 0;
        g_signStreak = 0;
    }
    if (fscanf(fp, "%10s", g_lastSignDate) != 1)
    {
        g_lastSignDate[0] = '\0';
    }
    if (strcmp(g_lastSignDate, "-") == 0)
    {
        g_lastSignDate[0] = '\0';
    }
    if (fscanf(fp, "%d", &g_scoreCount) != 1)
    {
        g_scoreCount = 0;
    }
    if (g_scoreCount < 0)
    {
        g_scoreCount = 0;
    }
    if (g_scoreCount > 50)
    {
        g_scoreCount = 50;
    }
    for (i = 0; i < g_scoreCount; i++)
    {
        if (fscanf(fp, "%19s %29s %f",
                   g_scores[i].id, g_scores[i].name, &g_scores[i].score) != 3)
        {
            g_scoreCount = i;
            break;
        }
    }
    fclose(fp);
}

void saveData()
{
    FILE *fp = fopen("data.txt", "w");
    int i;

    if (fp == NULL)
    {
        printf("数据文件保存失败！\n");
        return;
    }
    fprintf(fp, "%d\n", g_hasStudent);
    if (g_hasStudent)
    {
        fprintf(fp, "%s %s %s %s %s\n",
                g_student.id, g_student.name, g_student.gender,
                g_student.dorm, g_student.phone);
    }
    fprintf(fp, "%d %d\n", g_signTotal, g_signStreak);
    fprintf(fp, "%s\n", g_lastSignDate[0] != '\0' ? g_lastSignDate : "-");
    fprintf(fp, "%d\n", g_scoreCount);
    for (i = 0; i < g_scoreCount; i++)
    {
        fprintf(fp, "%s %s %.2f\n",
                g_scores[i].id, g_scores[i].name, g_scores[i].score);
    }
    fclose(fp);
}
