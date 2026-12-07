/*
 * Effective C 2nd ed. - Chapter 3, Exercise 2
 * int를 float로 변환할 때 정밀도가 손실되는 예를 찾는다.
 *
 * 핵심: float의 유효숫자는 2진수 24자리(FLT_MANT_DIG)다.
 *       2^24 = 16777216까지는 모든 정수를 정확히 표현하지만,
 *       2^24 + 1 = 16777217은 25자리가 필요해서 16777216으로 반올림된다.
 */
#include <stdio.h>
#include <float.h>

int main(void)
{
    printf("%d\n", FLT_MANT_DIG);
    int i = 16777217;
    float f = (float)i;
    printf("int:   %d\n", i);
    printf("float: %.1f\n", f);
    return 0;
}
