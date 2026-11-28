/* ============================================
 * Day 4 / Cards (Lanqiao 2021, fill-in-blank)
 * Cards 0-9, each has 2021 copies.
 * Spell 1, 2, 3, ... until some digit runs out.
 * Output: the largest number that can be spelled.
 *
 * The frame is complete. Fill the 3 blanks marked FILL.
 * ============================================ */
#include <stdio.h>

#define TOTAL 2021    /* copies of each digit */
#define MAXN  100000    /* safety limit, avoid infinite loop */

int used[10];           /* used[d] = how many cards of digit d are left */

int main(void) {
    int i, t, d;
    int ok = 1;         /* 1 = still can spell, 0 = cannot */
    int ans = 0;        /* the last number spelled successfully */

    /* ---- Step 1: init, every digit starts with TOTAL copies ---- */
    for (d = 0; d < 10; d++) {
        used[d] = TOTAL;
    }

    /* ---- Step 2: try 1, 2, 3, ... while ok ---- */
    for (i = 1; ok; i++) {
        t = i;

        /* split i into digits, from the last one */
        while (t > 0) {
            d = t % 10;             /* last digit */
            t = t / 10;             /* drop it */

            if (used[d] == 0) {     /* this digit is gone -> i cannot be spelled */
                ok = 0;
                break;                   /* FILL 1: one keyword, jump out of this while */
            }

            used[d]-=1;                       /* FILL 2: this digit costs one card */
        }

        if (ok) {
            ans=i;                       /* FILL 3: i is spelled, remember it */
        }
    }

    /* ---- Step 3: print ---- */
    printf("%d\n", ans);
    return 0;
}
