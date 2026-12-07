/*
 * Effective C 2nd ed. - Chapter 3, Exercise 1
 * Listing 3-2의 show_classification 함수를 여러 double 값으로 호출해서
 * switch의 모든 case를 실행해 본다.
 * (책의 Listing 3-2에는 함수를 닫는 마지막 } 가 빠져 있다)
 *
 * 핵심: double에는 normal 외에도 zero, ±Inf, NaN, subnormal이 있다.
 *       DBL_MIN은 "가장 작은 normal 양수"라서 그 자체는 normal이고,
 *       subnormal을 만들려면 DBL_MIN / 2처럼 0과 DBL_MIN 사이의 값이 필요하다.
 */
#include <stdio.h>
#include <math.h>
#include <float.h>

const char *show_classification(double x)
{
    switch (fpclassify(x))
    {
        case FP_INFINITE:  return "Inf";
        case FP_NAN:       return "NaN";
        case FP_NORMAL:    return "normal";
        case FP_SUBNORMAL: return "subnormal";
        case FP_ZERO:      return "zero";
        default:           return "unknown";
    }
}

int main(void)
{
    printf("1.0 -> %s\n", show_classification(1.0));
    printf("INFINITY -> %s\n", show_classification(INFINITY));
    printf("NAN -> %s\n", show_classification(NAN));
    printf("ZERO -> %s\n", show_classification(0.0));
    printf("SUBNORMAL -> %s\n", show_classification(DBL_MIN / 2));
    return 0;
}
