#include <stdio.h>

struct student {
    char name[5];
    int score[3];
    int total;
    double avg;
    int pass;       /* 1: 합격, 0: 불합격 */
    int rank;
};

void read_data(struct student *s)          /* 한 학생의 데이터를 입력만 받음 */
{
    scanf("%s %d %d %d", s->name, &s->score[0], &s->score[1], &s->score[2]);
}

void calculate(struct student *s)          /* 총점, 평균, 합격 여부 */
{
    s->total = s->score[0] + s->score[1] + s->score[2];
    s->avg = s->total / 3.0;
    s->pass = (s->avg >= 60);
}

void ranking(struct student p[], int n)    /* 합격생의 석차만 계산 (동일 석차 없음) */
{
    int i, j;
    for (i = 0; i < n; i++) {
        p[i].rank = 1;
        for (j = 0; j < n; j++)
            if (p[j].total > p[i].total) p[i].rank++;
    }
}

int main(void)
{
    struct student s[10], p[10];           /* p: 합격생만 모은 배열 */
    int i, r, np = 0;

    for (i = 0; i < 10; i++) {
        read_data(&s[i]);
        calculate(&s[i]);
        if (s[i].pass) p[np++] = s[i];     /* 구조체는 = 로 통째로 복사됨 */
    }

    ranking(p, np);

    for (r = 1; r <= np; r++)              /* 석차 1등부터 차례로 찾아 출력 */
        for (i = 0; i < np; i++)
            if (p[i].rank == r)
                printf("%d %s %d %.2f\n", p[i].rank, p[i].name, p[i].total, p[i].avg);

    return 0;
}
