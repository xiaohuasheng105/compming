#include <stdio.h>
#include <string.h>

/* 이름 오름차순(같은 이름이면 학과명 오름차순)으로 학생 번호 ord[]를 정렬 */
void sort_by_name(char name[][10], char dept[][10], int ord[], int n)
{
    int i, j, t, c;

    for (i = 0; i < n; i++) ord[i] = i;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++) {
            c = strcmp(name[ord[j]], name[ord[j + 1]]);
            if (c > 0 || (c == 0 && strcmp(dept[ord[j]], dept[ord[j + 1]]) > 0)) {
                t = ord[j]; ord[j] = ord[j + 1]; ord[j + 1] = t;
            }
        }
}

/* 정렬된 순서대로 학번을 만듦: 이름이 바뀔 때마다 순번 +1, 동명이인이면 학과 코드 2자를 앞에 붙임 */
void make_id(char name[][10], char dept[][10], int ord[], int n, char id[][5])
{
    int k, i, seq = 0, dup;

    for (k = 0; k < n; k++) {
        i = ord[k];
        if (k == 0 || strcmp(name[i], name[ord[k - 1]]) != 0) seq++;

        dup = (k > 0     && strcmp(name[i], name[ord[k - 1]]) == 0) ||
              (k < n - 1 && strcmp(name[i], name[ord[k + 1]]) == 0);

        if (dup) sprintf(id[i], "%c%c%02d", dept[i][0], dept[i][1], seq);
        else     sprintf(id[i], "%02d", seq);
    }
}

int main(void)
{
    char dept[10][10], name[10][10], id[10][5];
    int ord[10], k, i;

    for (i = 0; i < 10; i++)
        scanf("%s %s", dept[i], name[i]);     /* 학과명 학생이름 */

    sort_by_name(name, dept, ord, 10);
    make_id(name, dept, ord, 10, id);

    for (k = 0; k < 10; k++) {
        i = ord[k];
        printf("%s: %s %s\n", name[i], id[i], dept[i]);
    }
    return 0;
}
