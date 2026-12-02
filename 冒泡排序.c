/* ==========================================================
 * Day 9 / Bubble sort practice
 * ----------------------------------------------------------
 * 题目：成绩排名（冒泡排序）
 *
 * 输入格式：
 *   第一行：n，成绩个数
 *   第二行：n 个 0~100 的整数，用空格分隔
 *
 * 输出格式：
 *   一行，把这 n 个成绩按从高到低排序后输出，数字之间用空格分隔
 *
 * 样例输入：
 *   5
 *   78 92 65 88 71
 *
 * 样例输出：
 *   92 88 78 71 65
 *
 * 要求：
 *   1. 自己写冒泡排序，不许用 qsort
 *   2. 内层循环每一轮少比一次（用上"末尾已排好"这个事实）
 *   3. n <= 1000，成绩是 0~100 的整数
 *
 * 附加题（主程序跑通之后再改）：
 *   不输出排序结果，只输出"一共交换了几次"
 *   先手算 78 92 65 88 71 这组该是几次，再让程序跑，对一下
 * ========================================================== */

/* ---- NOTE (2026-12-02) ----
 * 本题原始要求是降序，但附加题（数交换次数）只有升序版才对得上"逆序对"。
 * 本文件保留的是【升序 + 交换次数】版本：
 *   输入  5 / 78 92 65 88 71   ->   65 71 78 88 92 / 6 次
 *   要降序：把 a[j] > a[j+1] 改成 a[j] < a[j+1] 即可，
 *           此时交换次数变成 4（因为它数的是"顺序对"）。
 * 自检：逆序对 6 + 顺序对 4 = 10 = C(5,2)
 */
#include <stdio.h>

#define MAXN 1005

int a[MAXN];

int main(void) {
    int n, i, j, temp,t,cnt=0;

    scanf("%d",&n);/* ---- 1. read n ---- */
    for (i=0;i<n;i++){
    
    	scanf("%d",&a[i]);
    	
	}
	for (i=0;i<n;i++){
		for (j=0;j<(n-i-1);j++){
			if(a[j]>a[j+1]){
				temp=a[j];
				a[j]=a[j+1];
				a[j+1]=temp;
				cnt++;
			}
		}
	}
	for (i = 0; i < n; i++) {
		printf("%d ", a[i]);
	}
	printf("\n%d\n",cnt);


    /* ---- 3. bubble sort, DESCENDING (largest first) ---- */


    /* ---- 4. print the sorted array ---- */


    return 0;
}

/* ==========================================================
 * CHECKLIST BEFORE YOU WRITE  (read this, then write code)
 * ----------------------------------------------------------
 * A. SWAP: you need a temp variable, and the 3 lines have a
 *    fixed order. Write it wrong and a value disappears.
 *
 * B. INNER BOUND: in round i (i starts at 0), the inner loop
 *    should stop at  n - 1 - i .
 *    Why? After round i, the last i+1 positions are already
 *    final. Comparing them again is wasted work.
 *
 * C. OUTER ROUNDS: n - 1 rounds are enough. The last remaining
 *    element is already in place by itself.
 *
 * D. DESCENDING ORDER: you swap when  a[j] < a[j+1]
 *    (if you were sorting ascending it would be a[j] > a[j+1]).
 *
 * E. PRINT: space between numbers. A trailing space is usually
 *    accepted, but a missing space is not.
 * ========================================================== */

/* ==========================================================
 * TEST CASES  (all four must pass)
 * ----------------------------------------------------------
 * 1) in:  5 / 78 92 65 88 71      out: 92 88 78 71 65
 * 2) in:  1 / 60                  out: 60
 * 3) in:  4 / 5 5 5 5             out: 5 5 5 5
 * 4) in:  5 / 90 85 70 60 50      out: 90 85 70 60 50
 *         (already sorted: if your inner bound is wrong you
 *          may still get this right, so also check case 1)
 * ========================================================== */

/* ==========================================================
 * EXTRA: COUNT THE SWAPS
 * ----------------------------------------------------------
 * Change the program so it prints ONLY the number of swaps.
 * Hand-count case 1 first, then compare with the program.
 *
 * The number of swaps equals the number of "inversions":
 * a pair (i, j) with i < j and a[i] > a[j].
 * ========================================================== */
