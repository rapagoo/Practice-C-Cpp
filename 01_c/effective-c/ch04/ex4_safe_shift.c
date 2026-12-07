/*
 * Effective C 2nd ed. - Chapter 4, Exercise 4 (자체 문제)
 * Listing 4-5(안전한 오른쪽 시프트)를 참고해 안전한 왼쪽 시프트 함수 safe_shl을 만든다.
 *
 * 핵심: 시프트 횟수가 왼쪽 피연산자의 비트 폭 이상이면 미정의 동작이다.
 *       비트 폭은 32로 하드코딩하지 않고 sizeof(unsigned int) * CHAR_BIT로 계산한다.
 *       n이 unsigned라 음수 검사는 필요 없다.
 */
#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

// x를 n비트만큼 왼쪽으로 시프트한 결과를 *out에 저장한다.
// n이 범위를 벗어나면 false를 돌려주고 *out은 건드리지 않는다.
bool safe_shl(unsigned int x, unsigned int n, unsigned int *out)
{
    if (n >= sizeof(unsigned int) * CHAR_BIT) return false;
    *out = x << n;
    return true;
}

int main(void)
{
    unsigned int result;
    unsigned int shifts[] = {0, 1, 31, 32, 100};
    int count = sizeof(shifts) / sizeof(shifts[0]);

    for (int i = 0; i < count; i++)
    {
        if (safe_shl(1u, shifts[i], &result))
        {
            printf("1u << %3u = %u\n", shifts[i], result);
        }
        else
        {
            printf("1u << %3u = error\n", shifts[i]);
        }
    }
    return 0;
}
