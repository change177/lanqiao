/* ============================================
 * Day 7 / warm-up: recursion
 * Goal 1: print 1 2 3 4 5 in order
 * Goal 2: then move the printf line BELOW the recursive call
 *         and see what happens.
 * ============================================ */
#include <stdio.h>

/* f(i, n): handle position i, stop after n */
void f(int i, int n) {
    if (i > n) return;      /* 1. exit */

    printf("%d",i);
    f(i + 1, n);            /* 3. go one level deeper */
   
}

int main(void) {
    f(1, 5);
    printf("\n");
    return 0;
}

/* ---- after it prints 1 2 3 4 5, do this ----
 *
 * Move the print line so it comes AFTER  f(i + 1, n);
 * Run again. Write down what you get, and think:
 *   why does the order flip?
 *
 * That single difference (do-then-recurse vs recurse-then-do)
 * is exactly the difference between:
 *   - printing a path as you walk DOWN  (DFS pre-order)
 *   - printing it as you walk BACK UP   (post-order)
 */
