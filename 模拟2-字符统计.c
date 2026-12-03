/* ==========================================================
 * 模拟测试 2/4 · 字符统计
 * ----------------------------------------------------------
 * 输入：
 *   一行字符，可能包含空格（长度不超过 200）
 *
 * 输出：
 *   一行四个数：大写字母数 小写字母数 数字数 其他字符数
 *
 * 样例输入：
 *   Hello World 123!
 * 样例输出：
 *   2 8 3 3
 *
 * 样例输入 2（全是空格也算其他字符）：
 *   a b
 * 样例输出 2：
 *   0 2 0 1
 * ========================================================== */

#include <stdio.h>

#define MAXN 210

char s[MAXN];

int main(void) {
    int i;
    int up = 0, low = 0, dig = 0, other = 0;
	fgets(s, 210, stdin);
for (i = 0; s[i] != '\0'; i++) {
    if (s[i] == '\n') continue;
    if (s[i] >= '0' && s[i] <= '9')           dig++;
    else if (s[i] >= 'A' && s[i] <= 'Z')      up++;
    else if (s[i] >= 'a' && s[i] <= 'z')      low++;
    else                other++;
}
printf("%d %d %d %d\n", up, low, dig, other);
    /* ---- 1. read a whole line (may contain spaces) ---- */
    /* 用 fgets(s, MAXN, stdin)；注意它会连换行符一起读进来 */


    /* ---- 2. walk through the string until '\0' ---- */
    /* 注意：换行符 '\n' 不要算进"其他字符" */


    /* ---- 3. print the four counters ---- */


    return 0;
}

/* TEST CASES
 * 1) in:  Hello World 123!     out: 2 8 3 3
 * 2) in:  a b                  out: 0 2 0 1
 * 3) in:  123456               out: 0 0 6 0
 * 4) in:  (empty line)         out: 0 0 0 0
 *
 * HINTS (English)
 *  - 'A' <= c && c <= 'Z'  is an uppercase letter
 *  - 'a' <= c && c <= 'z'  is a lowercase letter
 *  - '0' <= c && c <= '9'  is a digit
 *  - anything else, except '\n', counts as "other"
 */
