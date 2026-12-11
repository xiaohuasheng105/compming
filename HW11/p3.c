#include <stdio.h>

struct course {
    char code[5];
    char name[5];
    char dept[5];
};

struct student {
    char name[5];
    struct course c[10];
    int n;              /* 수강 과목 수 */
};

int main(void)
{
    struct student s[10], t;
    struct course c;
    int i, j, k;

    for (i = 0; i < 10; i++) {
        printf("%d번 학생 이름: ", i + 1);
        scanf("%s", s[i].name);
        printf("과목코드 과목명 학과명 (끝: ^Z)\n");

        s[i].n = 0;
        while (scanf("%s %s %s", c.code, c.name, c.dept) == 3)   /* ^Z가 나올 때까지 */
            s[i].c[s[i].n++] = c;

        clearerr(stdin);                /* ^Z로 생긴 EOF 상태를 풀어야 다음 학생을 입력받을 수 있음 */
    }

    for (i = 0; i < 9; i++)             /* 수강 과목 수 오름차순 */
        for (j = 0; j < 9 - i; j++)
            if (s[j].n > s[j + 1].n) { t = s[j]; s[j] = s[j + 1]; s[j + 1] = t; }

    for (i = 0; i < 10; i++) {
        printf("%s %d", s[i].name, s[i].n);
        for (k = 0; k < s[i].n; k++) printf(" %s", s[i].c[k].name);
        printf("\n");
    }
    return 0;
}
