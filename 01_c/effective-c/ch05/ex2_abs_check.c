/*
 * Effective C 2nd ed. - Chapter 5, Exercise 2 (방법 1: 미리 검사)
 * Listing 5-13의 absolute_value에 남아 있는 버그를 고친다.
 *
 * 버그: 2의 보수에서 INT_MIN(-2147483648)의 절댓값 2147483648은 int로 표현할 수 없다.
 *       -INT_MIN은 부호 있는 오버플로라 미정의 동작이고, x86에서는 보통 음수가 그대로 나온다.
 *
 * 해결: CERT INT32-C 방식으로 연산 전에 결과가 표현 가능한지 검사한다.
 *       정상 결과는 항상 0 이상이므로 -1을 에러 표시(센티널)로 쓴다.
 *       호출자는 반환값이 ABS_ERROR인지 반드시 검사해야 한다.
 */
#include <stdio.h>
#include <limits.h> // INT_MIN, INT_MAX

#define ABS_ERROR (-1)

int absolute_value(int a)
{
    if (a == INT_MIN) return ABS_ERROR;  // a < 0 검사보다 먼저 해야 -a에 도달하지 않음
    if (a < 0)
    {
        return -a;
    }
    return a;
}

int main(void)
{
    int tests[] = {INT_MIN, -1, 0, 1, INT_MAX};
    int count = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < count; i++)
    {
        int r = absolute_value(tests[i]);
        if (r == ABS_ERROR) {
            printf("absolute_value(%d) = error\n", tests[i]);
        } else {
            printf("absolute_value(%d) = %d\n", tests[i], r);
        }
    }
    return 0;
}
