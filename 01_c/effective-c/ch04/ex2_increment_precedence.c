/*
 * Effective C 2nd ed. - Chapter 4, Exercise 2 (자체 문제)
 * Listing 4-3의 ++*p, *p++에 (*p)++를 더해 세 식의 결과를 예측하고 확인한다.
 *
 * 핵심: 후위 ++는 *보다 우선순위가 높아서 *q++는 *(q++), 즉 포인터를 올린다.
 *       전위 ++와 *는 우선순위가 같고 오른쪽 결합이라 ++*p는 ++(*p), 즉 값을 올린다.
 *       전위는 올린 뒤의 값, 후위는 올리기 전의 값을 돌려준다.
 */
#include <stdio.h>

int main(void)
{
    char a[] = "cba";
    char *p = a;
    printf("++*p   : %c\n", ++*p);
    printf("  after: a = \"%s\", *p = %c\n\n", a, *p);

    char b[] = "xyz";
    char *q = b;
    printf("*q++   : %c\n", *q++);
    printf("  after: b = \"%s\", *q = %c\n\n", b, *q);

    char c[] = "mno";
    char *r = c;
    printf("(*r)++ : %c\n", (*r)++);
    printf("  after: c = \"%s\", *r = %c\n", c, *r);

    return 0;
}
