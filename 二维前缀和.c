/* ============================================
 * Day 5 / 2D prefix sum  -- NC226333
 * n rows, m cols, q queries.
 * Query: x1 y1 x2 y2 -> sum of the sub-matrix
 *
 *   s[i][j] = sum of the rectangle (1,1) .. (i,j)
 *
 * build:
 *   s[i][j] = s[i-1][j] + s[i][j-1] - s[i-1][j-1] + a[i][j]
 *             ^^^^^^^^^^   ^^^^^^^^^^   ^^^^^^^^^^^^
 *             above         left        overlap, added twice -> subtract once
 *
 * Fill the 1 blank marked FILL (the query).
 * ============================================ */
#include <stdio.h>

#define MAXN 1005

int a[MAXN][MAXN];
long long s[MAXN][MAXN];    /* again long long: the sum can be big */

int main(void) {
    int n, m, q, i, j, t, x1, y1, x2, y2;

    scanf("%d %d %d", &n, &m, &q);

    /* ---- read the matrix, 1-based ---- */
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= m; j++) {
            scanf("%d", &a[i][j]);
        }
    }

    /* ---- build ---- */
    for (i = 1; i <= n; i++) {
        for (j = 1; j <= m; j++) {
            s[i][j] = s[i-1][j] + s[i][j-1] - s[i-1][j-1] + a[i][j];
        }
    }

    /* ---- answer q queries ---- */
    for (t = 0; t < q; t++) {
        scanf("%d %d %d %d", &x1, &y1, &x2, &y2);
        printf("%lld\n", s[x2][y2] - s[x1-1][y2] - s[x2][y1-1] + s[x1-1][y1-1]);
    }

    return 0;
}

/* ---- hint for the query ----
 * You want the block (x1,y1) .. (x2,y2).
 * Big block s[x2][y2] minus what is outside on the top and on the left.
 * The top-left corner gets subtracted twice -> add it back once.
 */
