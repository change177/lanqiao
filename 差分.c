/* ============================================
 * Day 6 / Difference array  -- NC226303
 * Read n numbers, then m operations.
 * Each operation: l r k   -> add k to a[l..r]
 * At the end print the whole array.
 *
 *   d[i] = a[i] - a[i-1]        (d is the difference array)
 *   a[i] = d[1] + ... + d[i]    (a is the prefix sum of d)
 *
 * range add:
 *   d[l]     += k        <- everything from l on goes up by k
 *   d[r + 1] -= k        <- ...and stops going up after r
 *
 * Fill the 2 blanks marked FILL.
 * ============================================ */
#include <stdio.h>

#define MAXN 100005

long long a[MAXN];
long long d[MAXN + 2];  /* +2: d[r+1] must be valid even when r == n */

int main(void) {
    int n, m, i, l, r, k;

    scanf("%d %d", &n, &m);

    for (i = 1; i <= n; i++) {
        scanf("%lld", &a[i]);
    }

    /* ---- build the difference array ---- */
    for (i = 1; i <= n; i++) {
        d[i]=a[i]-a[i-1];   /* FILL 1: d[i] = ? - ? */
    }

    /* ---- m range-add operations ---- */
    for (i = 0; i < m; i++) {
        scanf("%d %d %d", &l, &r, &k);
        d[l]+=k;   /* FILL 2: two lines, d[l] and d[r+1] */
        d[r+1]-=k;
    }

    /* ---- restore a from d (prefix sum), then print ---- */
    for (i = 1; i <= n; i++) {
        d[i] = d[i] + d[i-1];
    }
    for (i = 1; i <= n; i++) {
        printf("%lld ", d[i]);
    }
    printf("\n");

    return 0;
}
