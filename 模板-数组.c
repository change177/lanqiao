/* ============================================
 * 蓝桥杯 C/C++ 组  数组版模板
 * 一维数组读入、遍历、求最大值
 * ============================================ */
#include <stdio.h>

#define MAXN 100005

int a[MAXN];

int main(void) {
    int n, i, best;

    if (scanf("%d", &n) != 1) return 0;
    for (i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
    }

    best = a[0];
    for (i = 1; i < n; ++i) {
        if (a[i] > best) best = a[i];
    }

    printf("%d\n", best);
    return 0;
}