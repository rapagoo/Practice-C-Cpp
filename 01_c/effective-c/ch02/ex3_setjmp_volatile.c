/*
 * Effective C 2nd ed. - Chapter 2, Exercise 3
 * volatile 한정자를 알맞게 써서 아래 프로그램을 고친다. (힌트: 최적화 빌드에서만 문제가 드러날 수 있다)
 *
 * 의도한 흐름: 1회차 foo=5 → foo=6, longjmp(1) → 2회차 foo!=5 → "hi" 출력, longjmp(2) → 종료
 *
 * 문제: -O2에서는 foo가 레지스터에만 놓일 수 있다. longjmp는 setjmp 시점의 레지스터를 복원하므로
 *       foo가 다시 5로 돌아가고, foo != 5가 영원히 거짓이 되어 무한 루프에 빠진다.
 *       (C 표준: setjmp를 호출한 함수의 지역 변수 중 volatile이 아니고 setjmp 이후에 바뀐 것은
 *        longjmp 뒤 값이 정해지지 않는다.)
 *
 * 수정: foo를 volatile로 선언해 읽기·쓰기를 매번 실제 메모리에서 하게 만든다.
 */
#include <stdlib.h>
#include <stdio.h>
#include <setjmp.h>

static jmp_buf buf;

int main(void)
{
    volatile int foo = 5; /* 원래 코드: int foo = 5; */

    if (setjmp(buf) != 2)
    {
        if (foo != 5)
        {
            puts("hi");
            longjmp(buf, 2);
        }
        foo = 6;
        longjmp(buf, 1);
    }
    return EXIT_SUCCESS;
}
