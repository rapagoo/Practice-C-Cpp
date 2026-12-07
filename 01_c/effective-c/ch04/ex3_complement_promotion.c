/*
 * Effective C 2nd ed. - Chapter 4, Exercise 3 (자체 문제)
 * unsigned char 0xFF에 ~를 하면 0x00이 아니라 음수 int가 나오는 이유를 확인하고 고친다.
 *
 * 핵심: ~ 연산 전에 unsigned char가 int로 승격된다(0x000000FF).
 *       ~는 32비트 전체를 뒤집어서 0xFFFFFF00(-256)이 된다.
 *       결과를 다시 unsigned char로 잘라 내면 의도한 0x00을 얻는다.
 */
#include <stdio.h>
#include <limits.h>

int main(void)
{
    unsigned char uc = UCHAR_MAX;   // 0xFF
    int before = ~uc;                // 승격 때문에 -256
    int i = (unsigned char)~uc;      // 수정: 8비트로 잘라 냄

    printf("uc       = %u (0x%X)\n", uc, uc);
    printf("~uc      = %d (0x%X)\n", before, (unsigned int)before);
    printf("fixed    = %d (0x%X)\n", i, (unsigned int)i);

    return 0;
}
