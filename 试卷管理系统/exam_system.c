// 试卷管理系统：从选择题、填空题两个题库文件中随机抽题，生成试卷和答案

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAXS 300
#define MAXN 1000

// type=1 选择题，type=2 填空题
typedef struct node {
    int id;
    int type;
    char q[MAXS];
    char A[MAXS], B[MAXS], C[MAXS], D[MAXS];
    char ans[MAXS];
    struct node *next;
} Node;

Node *head = NULL;
int ccount = 0, fcount = 0;
int maxid = 0;

/* 读入一行，去掉换行符 */
void readline(char *prompt, char *s)
{
    printf("%s", prompt);
    if (fgets(s, MAXS, stdin) == NULL) exit(0);   // 输入结束就退出
    s[strcspn(s, "\r\n")] = '\0';
}

/* 读入一个整数，要求在 low~high 之间 */
int readint(char *prompt, int low, int high)
{
    char s[MAXS];
    int n;
    while (1) {
        readline(prompt, s);
        if (sscanf(s, "%d", &n) == 1 && n >= low && n <= high) return n;
        printf("输入错误，请输入%d到%d之间的整数！\n", low, high);
    }
}

/* 读入非空字符串 */
void readstr(char *prompt, char *s)
{
    while (1) {
        readline(prompt, s);
        if (strlen(s) > 0) return;
        printf("内容不能为空！\n");
    }
}

/* 把结点加到链表末尾 */
void append(Node *p)
{
    Node *q;
    p->next = NULL;
    if (head == NULL) head = p;
    else {
        q = head;
        while (q->next != NULL) q = q->next;
        q->next = p;
    }
}

/* 保存题库：type=1 保存选择题，type=2 保存填空题 */
void saveFile(char *file, int type)
{
    FILE *fp = fopen(file, "w");
    Node *p;
    if (fp == NULL) return;
    for (p = head; p != NULL; p = p->next) {
        if (p->type != type) continue;
        if (type == 1)
            fprintf(fp, "%d|%s|%s|%s|%s|%s|%s\n", p->id, p->q, p->A, p->B, p->C, p->D, p->ans);
        else
            fprintf(fp, "%d|%s|%s\n", p->id, p->q, p->ans);
    }
    fclose(fp);
}

/* 读入两个题库文件 */
void load()
{
    FILE *fp;
    char line[1000];
    char *t[7];
    Node *p;
    int type, i;
    for (type = 1; type <= 2; type++) {
        fp = fopen(type == 1 ? "choice_bank.txt" : "fill_bank.txt", "r");
        if (fp == NULL) continue;
        while (fgets(line, sizeof(line), fp) != NULL) {
            t[0] = strtok(line, "|\r\n");
            for (i = 1; i < (type == 1 ? 7 : 3); i++) t[i] = strtok(NULL, "|\r\n");
            if (t[0] == NULL || (type == 1 ? t[6] == NULL : t[2] == NULL)) continue;
            p = (Node *)malloc(sizeof(Node));
            p->id = atoi(t[0]);
            p->type = type;
            strcpy(p->q, t[1]);
            if (type == 1) {
                strcpy(p->A, t[2]); strcpy(p->B, t[3]);
                strcpy(p->C, t[4]); strcpy(p->D, t[5]);
                strcpy(p->ans, t[6]);
                ccount++;
            } else {
                strcpy(p->ans, t[2]);
                fcount++;
            }
            append(p);
            if (p->id > maxid) maxid = p->id;
        }
        fclose(fp);
    }
}

/* 按编号查找 */
Node *find(int id)
{
    Node *p = head;
    while (p != NULL && p->id != id) p = p->next;
    return p;
}

/* 输出一道题 */
void print(Node *p)
{
    printf("编号%d [%s]\n", p->id, p->type == 1 ? "选择题" : "填空题");
    printf("题目：%s\n", p->q);
    if (p->type == 1) {
        printf("A.%s  B.%s  C.%s  D.%s\n", p->A, p->B, p->C, p->D);
    }
    printf("答案：%s\n", p->ans);
}

/* 添加试题 */
void addQuestion()
{
    int type;
    char s[MAXS];
    Node *p;
    type = readint("1.选择题 2.填空题\n请选择题型：", 1, 2);
    p = (Node *)malloc(sizeof(Node));
    p->id = ++maxid;
    p->type = type;
    readstr("请输入题干：", p->q);
    if (type == 1) {
        readstr("请输入选项A：", p->A);
        readstr("请输入选项B：", p->B);
        readstr("请输入选项C：", p->C);
        readstr("请输入选项D：", p->D);
        while (1) {
            readstr("请输入答案(A/B/C/D)：", s);
            s[0] = toupper(s[0]);
            if (strlen(s) == 1 && s[0] >= 'A' && s[0] <= 'D') break;
            printf("只能输入A、B、C、D中的一个字母！\n");
        }
        strcpy(p->ans, s);
        ccount++;
    } else {
        readstr("请输入答案：", p->ans);
        fcount++;
    }
    append(p);
    saveFile("choice_bank.txt", 1);
    saveFile("fill_bank.txt", 2);
    printf("添加成功，编号为%d\n", p->id);
}

/* 删除试题 */
void deleteQuestion()
{
    int id;
    Node *p, *pre;
    id = readint("请输入要删除的编号：", 1, 1000000);
    p = head;
    pre = NULL;
    while (p != NULL && p->id != id) {
        pre = p;
        p = p->next;
    }
    if (p == NULL) {
        printf("删除失败，没有这个编号！\n");
        return;
    }
    if (pre == NULL) head = p->next;
    else pre->next = p->next;
    if (p->type == 1) ccount--; else fcount--;
    free(p);
    saveFile("choice_bank.txt", 1);
    saveFile("fill_bank.txt", 2);
    printf("删除成功！\n");
}

/* 修改试题，只改选定的一项 */
void modifyQuestion()
{
    int id, k;
    char s[MAXS];
    Node *p;
    id = readint("请输入要修改的编号：", 1, 1000000);
    p = find(id);
    if (p == NULL) {
        printf("没有这个编号的题目！\n");
        return;
    }
    print(p);
    if (p->type == 1) {
        printf("1.题干 2.选项A 3.选项B 4.选项C 5.选项D 6.答案\n");
        k = readint("请选择要修改哪一项：", 1, 6);
        switch (k) {
            case 1: readstr("新题干：", p->q); break;
            case 2: readstr("新选项A：", p->A); break;
            case 3: readstr("新选项B：", p->B); break;
            case 4: readstr("新选项C：", p->C); break;
            case 5: readstr("新选项D：", p->D); break;
            case 6:
                while (1) {
                    readstr("新答案(A/B/C/D)：", s);
                    s[0] = toupper(s[0]);
                    if (strlen(s) == 1 && s[0] >= 'A' && s[0] <= 'D') break;
                    printf("只能输入A、B、C、D中的一个字母！\n");
                }
                strcpy(p->ans, s);
                break;
        }
    } else {
        k = readint("1.题干 2.答案\n请选择要修改哪一项：", 1, 2);
        if (k == 1) readstr("新题干：", p->q);
        else readstr("新答案：", p->ans);
    }
    saveFile("choice_bank.txt", 1);
    saveFile("fill_bank.txt", 2);
    printf("修改成功！\n");
}

/* 按编号查询 */
void queryQuestion()
{
    int id;
    Node *p;
    id = readint("请输入要查询的编号：", 1, 1000000);
    p = find(id);
    if (p != NULL) print(p);
    else printf("查无此题！\n");
}

/* 按题干关键字查询 */
void searchQuestion()
{
    char key[MAXS];
    Node *p;
    int n = 0;
    readstr("请输入关键字：", key);
    for (p = head; p != NULL; p = p->next) {
        if (strstr(p->q, key) != NULL) {
            print(p);
            n++;
        }
    }
    printf("共找到%d道题。\n", n);
}

/* 统计题目数量 */
void countQuestion()
{
    printf("选择题%d道，填空题%d道，共%d道。\n", ccount, fcount, ccount + fcount);
}

/* 随机生成试卷和答案 */
void makeExam()
{
    int n1, n2, i, j;
    Node *ca[MAXN], *fa[MAXN], *p, *t;
    FILE *fp;
    n1 = readint("请输入选择题数量：", 0, ccount);
    n2 = readint("请输入填空题数量：", 0, fcount);
    if (n1 + n2 == 0) {
        printf("题目总数不能为0！\n");
        return;
    }
    i = 0;
    for (p = head; p != NULL; p = p->next)
        if (p->type == 1) ca[i++] = p;
    for (i = ccount - 1; i > 0; i--) {          // 洗牌，打乱顺序
        j = rand() % (i + 1);
        t = ca[i];
        ca[i] = ca[j];
        ca[j] = t;
    }
    i = 0;
    for (p = head; p != NULL; p = p->next)
        if (p->type == 2) fa[i++] = p;
    for (i = fcount - 1; i > 0; i--) {
        j = rand() % (i + 1);
        t = fa[i];
        fa[i] = fa[j];
        fa[j] = t;
    }
    fp = fopen("exam.txt", "w");
    if (fp == NULL) {
        printf("无法生成试卷文件！\n");
        return;
    }
    if (n1 > 0) {
        fprintf(fp, "一、单项选择题（共%d题）\n", n1);
        for (i = 0; i < n1; i++) {
            fprintf(fp, "%d.%s\n", i + 1, ca[i]->q);
            fprintf(fp, "A.%s  B.%s  C.%s  D.%s\n", ca[i]->A, ca[i]->B, ca[i]->C, ca[i]->D);
        }
    }
    if (n2 > 0) {
        fprintf(fp, "%s、填空题（共%d题）\n", n1 > 0 ? "二" : "一", n2);
        for (i = 0; i < n2; i++) fprintf(fp, "%d.%s\n", i + 1, fa[i]->q);
    }
    fclose(fp);
    fp = fopen("answer.txt", "w");
    if (fp == NULL) {
        printf("无法生成答案文件！\n");
        return;
    }
    if (n1 > 0) {
        fprintf(fp, "一、选择题答案：");
        for (i = 0; i < n1; i++) fprintf(fp, "%d.%c  ", i + 1, ca[i]->ans[0]);
        fprintf(fp, "\n");
    }
    if (n2 > 0) {
        fprintf(fp, "%s、填空题答案：\n", n1 > 0 ? "二" : "一");
        for (i = 0; i < n2; i++) fprintf(fp, "%d.%s\n", i + 1, fa[i]->ans);
    }
    fclose(fp);
    printf("生成成功！试卷在exam.txt，答案在answer.txt。\n");
}

/* 备份题库 */
void backupQuestion()
{
    saveFile("choice_backup.txt", 1);
    saveFile("fill_backup.txt", 2);
    printf("备份成功！\n");
}

/* 清空题库 */
void clearQuestion()
{
    char s[MAXS];
    Node *p, *q;
    readstr("确定要清空所有题目吗？(y/n)：", s);
    if (s[0] != 'y' && s[0] != 'Y') {
        printf("已取消。\n");
        return;
    }
    for (p = head; p != NULL; p = q) {
        q = p->next;
        free(p);
    }
    head = NULL;
    ccount = fcount = maxid = 0;
    saveFile("choice_bank.txt", 1);
    saveFile("fill_bank.txt", 2);
    printf("已清空！\n");
}

int main()
{
    int op;
    srand((unsigned)time(NULL));
    load();
    while (1) {
        printf("\n========= 试卷管理系统 =========\n");
        printf("1.添加试题\n2.删除试题\n3.修改试题\n");
        printf("4.按编号查询\n5.按关键字查询\n6.题目统计\n");
        printf("7.生成试卷和答案\n8.备份题库\n9.清空题库\n0.退出\n");
        op = readint("请选择：", 0, 9);
        switch (op) {
            case 1: addQuestion(); break;
            case 2: deleteQuestion(); break;
            case 3: modifyQuestion(); break;
            case 4: queryQuestion(); break;
            case 5: searchQuestion(); break;
            case 6: countQuestion(); break;
            case 7: makeExam(); break;
            case 8: backupQuestion(); break;
            case 9: clearQuestion(); break;
            case 0:
                saveFile("choice_bank.txt", 1);
                saveFile("fill_bank.txt", 2);
                printf("已保存，再见！\n");
                return 0;
        }
    }
}
