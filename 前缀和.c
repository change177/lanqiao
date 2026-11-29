/* ============================================
 * Day 5 / Prefix sum (one dimensional)  -- DP34
 * Read n numbers, answer q queries.
 * Each query: l r  ->  sum of a[l..r]
 *
 *   s[0] = 0
 *   s[i] = s[i-1] + a[i]        <- build once, O(n)
 *   sum(l..r) = s[r] - s[l-1]   <- each query, O(1)
 *
 * Fill the 2 blanks marked FILL.
 * ============================================ */
#include <stdio.h>

#define MAXN 100005

int a[MAXN];
long long s[MAXN];      /* why long long? see note at the bottom */

int main(void) {
    int n, q, i, t, l, r;

    scanf("%d %d", &n, &q);

    for (i = 1; i <= n; i++) {
        scanf("%d", &a[i]);
    }

    /* ---- build prefix sums ---- */
    s[0] = 0;
    for (i = 1; i <= n; i++) {
        s[i]=a[i]+s[i-1];   /* FILL 1: s[i] = ... */
    }

    /* ---- answer q queries ---- */
    for (t = 0; t < q; t++) {
        scanf("%d %d", &l, &r);
        printf("%lld\n",s[r]-s[l-1]);   /* FILL 2: print the sum of a[l..r], newline */
    }

    return 0;
}

/* ---- note: why long long? ----
 * n <= 1e5 and each a[i] <= 1e9,
 * so the sum can reach 1e14. int holds about 2.1e9 -> overflow.
 * Overflow does NOT crash, it silently wraps to a wrong number.
 * That is the most annoying kind of bug in a contest.
 */
