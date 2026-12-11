#include <stdio.h>
#include <string.h>

struct applicant {
    char name[5];
    char major[5];
    int score;
    int pass;
    int rank;       /* 합격자 안에서의 등수 */
    char id[7];     /* 석차 2 + 전공 2 + 이름 2 = 6자 + '\0' */
};

struct major_cnt {
    char major[5];
    int cnt;
};

/* 합격자 등수와 학번 부여 */
void make_id(struct applicant a[], int n)
{
    int i, j;
    for (i = 0; i < n; i++)                    /* 합격 여부를 먼저 모두 정해야 등수를 셀 수 있음 */
        a[i].pass = (a[i].score >= 60);
    for (i = 0; i < n; i++) {
        if (!a[i].pass) continue;
        a[i].rank = 1;
        for (j = 0; j < n; j++)
            if (a[j].pass && a[j].score > a[i].score) a[i].rank++;
        sprintf(a[i].id, "%02d%c%c%c%c", a[i].rank,
                a[i].major[0], a[i].major[1], a[i].name[0], a[i].name[1]);
    }
}

/* pass 값이 같은 지원자만 전공별로 세어 m[]에 기록, 전공 수를 반환 */
int count_major(struct applicant a[], int n, int pass, struct major_cnt m[])
{
    int i, k, nm = 0;
    for (i = 0; i < n; i++) {
        if (a[i].pass != pass) continue;
        for (k = 0; k < nm; k++)
            if (strcmp(m[k].major, a[i].major) == 0) break;
        if (k == nm) {                         /* 처음 나온 전공 */
            strcpy(m[nm].major, a[i].major);
            m[nm].cnt = 0;
            nm++;
        }
        m[k].cnt++;
    }
    return nm;
}

/* 인원수 오름차순, 같으면 전공명 오름차순 */
void sort_major(struct major_cnt m[], int nm)
{
    int i, j;
    struct major_cnt t;
    for (i = 0; i < nm - 1; i++)
        for (j = 0; j < nm - 1 - i; j++)
            if (m[j].cnt > m[j + 1].cnt ||
               (m[j].cnt == m[j + 1].cnt && strcmp(m[j].major, m[j + 1].major) > 0)) {
                t = m[j]; m[j] = m[j + 1]; m[j + 1] = t;
            }
}

/* 학번 오름차순 */
void sort_id(struct applicant a[], int n)
{
    int i, j;
    struct applicant t;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++)
            if (strcmp(a[j].id, a[j + 1].id) > 0) {
                t = a[j]; a[j] = a[j + 1]; a[j + 1] = t;
            }
}

int main(void)
{
    struct applicant a[10], p[10];
    struct major_cnt m[10];
    int i, nm, np = 0, nf = 0;

    for (i = 0; i < 10; i++)
        scanf("%s %s %d", a[i].name, a[i].major, &a[i].score);

    make_id(a, 10);

    /* ① 불합격자 */
    for (i = 0; i < 10; i++) if (!a[i].pass) nf++;
    printf("[1] 불합격자 %d명\n", nf);
    for (i = 0; i < 10; i++)
        if (!a[i].pass) printf("%s %s %d\n", a[i].name, a[i].major, a[i].score);

    /* ② 전공별 불합격자 수 */
    nm = count_major(a, 10, 0, m);
    sort_major(m, nm);
    printf("[2]\n");
    for (i = 0; i < nm; i++) printf("%s %d\n", m[i].major, m[i].cnt);

    /* ③ 합격자를 학번 순으로 */
    for (i = 0; i < 10; i++) if (a[i].pass) p[np++] = a[i];
    sort_id(p, np);
    printf("[3] 합격자 %d명\n", np);
    for (i = 0; i < np; i++)
        printf("%s %s %s %d %d\n", p[i].id, p[i].name, p[i].major, p[i].score, p[i].rank);

    /* ④ 전공별 합격자 수 */
    nm = count_major(a, 10, 1, m);
    sort_major(m, nm);
    printf("[4]\n");
    for (i = 0; i < nm; i++) printf("%s %d\n", m[i].major, m[i].cnt);

    return 0;
}
