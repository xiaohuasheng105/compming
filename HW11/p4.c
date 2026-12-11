#include <stdio.h>
#include <string.h>

struct course {
    char code[5];
    char name[5];
    char prof[5];
    int cnt;            /* 수강 학생 수 */
};

struct student {
    char name[5];
    int ci[3];          /* 수강 과목이 course 목록의 몇 번째인지 */
    int n;
};

/* 코드로 과목을 찾고, 없으면 목록 끝에 추가. 과목의 위치를 반환 */
int add_course(struct course list[], int *nc, char *code, char *name, char *prof)
{
    int k;
    for (k = 0; k < *nc; k++)
        if (strcmp(list[k].code, code) == 0) break;
    if (k == *nc) {
        strcpy(list[k].code, code);
        strcpy(list[k].name, name);
        strcpy(list[k].prof, prof);
        list[k].cnt = 0;
        (*nc)++;
    }
    list[k].cnt++;
    return k;
}

/* mode 1: 수강 학생 수, 2: 교수명, 3: 과목명 기준 오름차순으로 ord[]를 정렬 */
int cmp(struct course *a, struct course *b, int mode)
{
    if (mode == 1 && a->cnt != b->cnt) return a->cnt - b->cnt;
    if (mode == 2) {
        int c = strcmp(a->prof, b->prof);
        if (c != 0) return c;
    }
    return strcmp(a->name, b->name);    /* 기본 기준 / 동점 처리: 과목명 */
}

void sort_courses(struct course list[], int nc, int ord[], int mode)
{
    int i, j, t;
    for (i = 0; i < nc; i++) ord[i] = i;
    for (i = 0; i < nc - 1; i++)
        for (j = 0; j < nc - 1 - i; j++)
            if (cmp(&list[ord[j]], &list[ord[j + 1]], mode) > 0) {
                t = ord[j]; ord[j] = ord[j + 1]; ord[j + 1] = t;
            }
}

int main(void)
{
    struct course list[30];             /* 서로 다른 과목: 최대 10명 x 3과목 */
    struct student s[10];
    int ord[30], nc = 0, i, k;
    char code[5], name[5], prof[5];

    for (i = 0; i < 10; i++) {
        printf("%d번 학생 이름: ", i + 1);
        scanf("%s", s[i].name);
        printf("과목코드 과목명 교수명 (끝: ^Z)\n");

        s[i].n = 0;
        while (scanf("%s %s %s", code, name, prof) == 3)          /* ^Z가 나올 때까지 */
            s[i].ci[s[i].n++] = add_course(list, &nc, code, name, prof);
        clearerr(stdin);
    }

    /* ① 수강 학생 수 오름차순 */
    sort_courses(list, nc, ord, 1);
    printf("[1]\n");
    for (k = 0; k < nc; k++) printf("%s %d\n", list[ord[k]].name, list[ord[k]].cnt);

    /* ② 교수 입력 → 담당 과목 출력 → "****"로 변경 → 교수명 오름차순 */
    printf("교수명: ");
    scanf("%s", prof);
    printf("[2] %s 담당:", prof);
    for (k = 0; k < nc; k++)
        if (strcmp(list[k].prof, prof) == 0) {
            printf(" %s", list[k].name);
            strcpy(list[k].prof, "****");
        }
    printf("\n");
    sort_courses(list, nc, ord, 2);
    for (k = 0; k < nc; k++) printf("%s %s\n", list[ord[k]].prof, list[ord[k]].name);

    /* ③ 과목명 오름차순 */
    sort_courses(list, nc, ord, 3);
    printf("[3]\n");
    for (k = 0; k < nc; k++) printf("%s %s\n", list[ord[k]].name, list[ord[k]].prof);

    /* ④ 모든 학생 */
    printf("[4]\n");
    for (i = 0; i < 10; i++) {
        printf("%s:", s[i].name);
        for (k = 0; k < s[i].n; k++)
            printf(" %s(%s)", list[s[i].ci[k]].name, list[s[i].ci[k]].prof);
        printf("\n");
    }
    return 0;
}
