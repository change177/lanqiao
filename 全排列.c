/* ============================================
 * Day 7 / DFS: permutations of 1..n
 * Print every permutation of 1..n, one per line.
 *
 * model: n empty slots, fill from the left.
 *   dfs(step) = "I am about to fill slot number step"
 *
 * Fill the 4 blanks marked FILL.
 * ============================================ */
#include <stdio.h>

int n;
int used[11];       /* global: ONE shared blackboard, all levels use it */
int path[11];       /* path[step] = the number placed in that slot */

void dfs(int step) {
    int v, i;

    /* ---- exit: all slots filled ---- */
    if (step > n) {
        for (i = 1; i <= n; i++) {
            printf("%d",path[i]);               /* FILL 1: print path[i] and a space */
        }
        printf("\n");
        return;
    }

    /* ---- try every candidate for this slot ---- */
    for (v = 1; v <= n; v++) {
        if (used[v]) continue;          /* already taken, skip it */

        used[v]=1;                               /* FILL 2: mark v as used */
        path[step]=v;                               /* FILL 3: put v into path[step] */

        dfs(step + 1);                  /* fill the next slot */

        used[v]=0;                               /* FILL 4: undo the mark (backtrack) */
    }
}

int main(void) {
    scanf("%d", &n);
    dfs(1);
    return 0;
}
