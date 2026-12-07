/*
 * Effective C 2nd ed. - Chapter 4, Exercise 1 (자체 문제)
 * 책의 is_odd 함수(n % 2 == 1)는 음수 홀수에서 false를 돌려준다. 이를 고친다.
 * (4장에는 책 연습문제가 없어서 본문 내용으로 직접 만든 문제)
 *
 * 핵심: C는 절삭 나눗셈(0 쪽으로 자름)이라 나머지의 부호가 피제수를 따라간다.
 *       -3 % 2 == -1 이므로 "== 1" 대신 "!= 0"으로 검사해야 한다.
 */
#include <stdio.h>
#include <stdbool.h>   // C23에서는 없어도 되지만, 구버전 호환용

bool is_odd(int n)
{
    return n % 2 != 0;
}

int main(void)
{
    int tests[] = {3, 4, -3, -4, 0};
    int count = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < count; i++)
    {
        printf("%3d %% 2 = %2d  -> is_odd: %s\n",
               tests[i], tests[i] % 2, is_odd(tests[i]) ? "true" : "false");
    }
    return 0;
}
