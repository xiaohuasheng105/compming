#include <stdio.h>
#include <string.h>

/* s에서 sub가 시작하는 위치(1부터)를 pos[]에 모두 기록하고 개수를 반환 */
int find_all(char *s, char *sub, int pos[])
{
    int i, n = 0;
    int ls = strlen(s), lsub = strlen(sub);

    for (i = 0; i + lsub <= ls; i++)
        if (strncmp(s + i, sub, lsub) == 0)
            pos[n++] = i + 1;
    return n;
}

int main(void)
{
    char s[60], sub[60];
    int pos[50], n, i;

    printf("string: ");
    fgets(s, sizeof(s), stdin);
    s[strcspn(s, "\n")] = '\0';           /* fgets가 저장한 \n 제거 */

    printf("substring: ");
    fgets(sub, sizeof(sub), stdin);
    sub[strcspn(sub, "\n")] = '\0';

    n = find_all(s, sub, pos);
    if (n == 0) {
        printf("NOT FOUND\n");
        return 0;
    }
    printf("%d %s found\n", n, sub);
    for (i = 0; i < n; i++) printf("%d:[%d] ", i + 1, pos[i]);
    printf("\n");
    return 0;
}
