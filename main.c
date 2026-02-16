#include <stdio.h>
#include <stdlib.h>

static int abs_int(int a) { return (a < 0) ? -a : a; }

int main() {
    int N;
    scanf("%d", &N);

    int *pos = (int*)malloc(sizeof(int) * N);
    int *mov = (int*)malloc(sizeof(int) * N);

    for (int i = 0; i < N; i++) {
        scanf("%d %d", &pos[i], &mov[i]);
    }

    int total = 1 << N;

    /* dp[mask] = mejor posición de bomba alcanzable usando exactamente mask */
    int *dp = (int*)malloc(sizeof(int) * total);
    int *prev_mask = (int*)malloc(sizeof(int) * total);
    int *prev_robot = (int*)malloc(sizeof(int) * total);

    for (int m = 0; m < total; m++) {
        dp[m] = -1;              /* -1 = imposible */
        prev_mask[m] = -1;
        prev_robot[m] = -1;
    }

    dp[0] = 0; /* bomba inicia en 0 */

    for (int mask = 0; mask < total; mask++) {
        if (dp[mask] < 0) continue;

        int b = dp[mask];

        for (int i = 0; i < N; i++) {
            if (mask & (1 << i)) continue;

            int costo = abs_int(pos[i] - b);
            if (costo <= mov[i]) {
                int b2 = b + (mov[i] - costo);
                int mask2 = mask | (1 << i);

                if (b2 > dp[mask2]) {
                    dp[mask2] = b2;
                    prev_mask[mask2] = mask;
                    prev_robot[mask2] = i;
                }
            }
        }
    }

    int mejor_mask = 0;
    for (int mask = 1; mask < total; mask++) {
        if (dp[mask] > dp[mejor_mask]) mejor_mask = mask;
    }

    int mejor_bomba = dp[mejor_mask];

    int *orden = (int*)malloc(sizeof(int) * N);
    int k = 0;

    int cur = mejor_mask;
    while (cur != 0) {
        int r = prev_robot[cur];
        orden[k++] = r;
        cur = prev_mask[cur];
    }

    printf("%d\n", k);

    for (int i = k - 1; i >= 0; i--) {
        printf("%d ", orden[i]);
    }
    printf("\n");

    printf("%d\n", mejor_bomba);

    free(pos);
    free(mov);
    free(dp);
    free(prev_mask);
    free(prev_robot);
    free(orden);

    return 0;
}
