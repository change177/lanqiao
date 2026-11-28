/* ============================================
 * Day 4 / Array + queries
 * Read n numbers into an array, then m queries.
 * Each query gives an index, print the value.
 *
 * Input format (0-based index!):
 *   n
 *   a[0] a[1] ... a[n-1]
 *   m
 *   k1
 *   k2
 *   ...
 *
 * NOTE: real contest problems say "the k-th" which is 1-based,
 *       then you must write a[k-1].
 * ============================================ */
#include <stdio.h>

#define MAXN 100005     /* why not a[n]? see note below */

int a[MAXN];

int main(void) {
    int n, m, i, k;

    /* ---- part 1: read n numbers ---- */
    scanf("%d", &n);
    for (i = 0; i < n; i++) {
        scanf("%d", &a[i]);
    }

    /* ---- part 2: answer m queries ---- */
    scanf("%d", &m);
    for (i = 0; i < m; i++) {
        scanf("%d",&k);   /* FILL 1: read one index into k */
        printf("%d\n",a[k-1]);   /* FILL 2: print a[?] with a newline */
    }

    return 0;
}

/* ---- note: why MAXN, not a[n]? ----
 * In C the array size must be known when the array is created.
 * n is only known after scanf, and "int a[n];" inside main
 * is a C99 extension many judges dislike (and Dev-C++ 5.11
 * defaults to C89). So we always open a big global array.
 */
