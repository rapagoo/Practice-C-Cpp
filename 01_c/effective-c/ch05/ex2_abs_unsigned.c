/*
 * Effective C 2nd ed. - Chapter 5, Exercise 2 (방법 3: unsigned 반환)
 * Listing 5-13의 absolute_value에 남아 있는 버그를 고친다.
 *
 * 해결: 결과를 unsigned int로 돌려준다. unsigned int는 2147483648을 담을 수 있다.
 *       부호 없는 연산은 오버플로가 UB가 아니라 2^32로 나눈 나머지로 정의되어 있으므로
 *       "unsigned로 변환한 다음 음수화"하면 모든 int 입력에서 올바른 절댓값이 나온다.
 *
 * 주의: (unsigned int)(-a)는 괄호 안의 -a가 int에서 먼저 실행되므로 여전히 UB다.
 *       부호 검사는 부호 정보가 있는 원래의 a로 해야 한다. (unsigned < 0은 항상 거짓)
 */
#include <stdio.h>
#include <limits.h> // INT_MIN, INT_MAX

unsigned int absolute_value(int a)
{
    if (a < 0)                      // 검사는 signed인 a로
    {
        return -(unsigned int)a;    // 변환 먼저, 그다음 음수화 (2^32 - 값)
    }
    return (unsigned int)a;
}

int main(void)
{
    int tests[] = {INT_MIN, -1, 0, 1, INT_MAX};
    int count = sizeof(tests) / sizeof(tests[0]);

    for (int i = 0; i < count; i++)
    {
        printf("absolute_value(%d) = %u\n", tests[i], absolute_value(tests[i]));
    }
    return 0;
}
