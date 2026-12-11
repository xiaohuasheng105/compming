#include <stdio.h>
#include <string.h>

/* key1 오름차순, 같으면 key2 오름차순으로 학생 번호 ord[]를 정렬 */
void sort_idx(char key1[][20], char key2[][20], int ord[], int n)
{
    int i, j, t, c;

    for (i = 0; i < n; i++) ord[i] = i;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - 1 - i; j++) {
            c = strcmp(key1[ord[j]], key1[ord[j + 1]]);
            if (c > 0 || (c == 0 && strcmp(key2[ord[j]], key2[ord[j + 1]]) > 0)) {
                t = ord[j]; ord[j] = ord[j + 1]; ord[j + 1] = t;
            }
        }
}

int main(void)
{
    char dept[10][20], name[10][20];
    int ord[10], k, i, cnt;

    for (i = 0; i < 10; i++)
        scanf("%s %s", dept[i], name[i]);     /* 학과명 이름 */

    /* ① 학과 오름차순, 학과 안에서 이름 오름차순 */
    sort_idx(dept, name, ord, 10);
    printf("[1]\n");
    for (k = 0; k < 10; k++) {
        i = ord[k];
        if (k == 0 || strcmp(dept[i], dept[ord[k - 1]]) != 0) {   /* 새 학과 */
            if (k > 0) printf("\n");
            printf("%s:", dept[i]);
        }
        printf(" %s", name[i]);
    }
    printf("\n");

    /* ② 같은 정렬 결과에서 학과별로 서로 다른 이름의 수 */
    printf("[2]\n");
    cnt = 0;
    for (k = 0; k < 10; k++) {
        i = ord[k];
        if (k == 0 || strcmp(dept[i], dept[ord[k - 1]]) != 0) cnt = 0;   /* 새 학과 */
        if (k == 0 || strcmp(dept[i], dept[ord[k - 1]]) != 0 ||
            strcmp(name[i], name[ord[k - 1]]) != 0) cnt++;              /* 새 이름 */
        if (k == 9 || strcmp(dept[i], dept[ord[k + 1]]) != 0)            /* 학과의 끝 */
            printf("%s: %d\n", dept[i], cnt);
    }

    /* ③ 전체를 이름 오름차순으로 다시 정렬, 이름별 인원 수 */
    sort_idx(name, dept, ord, 10);
    printf("[3]\n");
    cnt = 0;
    for (k = 0; k < 10; k++) {
        i = ord[k];
        cnt++;
        if (k == 9 || strcmp(name[i], name[ord[k + 1]]) != 0) {          /* 이름의 끝 */
            printf("%s: %d\n", name[i], cnt);
            cnt = 0;
        }
    }
    return 0;
}
