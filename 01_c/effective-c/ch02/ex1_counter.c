/*
 * Effective C 2nd ed. - Chapter 2, Exercise 1
 * Listing 2-11(카운터 예제)에 counter의 현재 값을 돌려주는 retrieve 함수를 추가한다.
 * (책에는 "Listing 2-6"으로 적혀 있지만 카운터 예제는 Listing 2-11)
 *
 * 핵심: 블록 스코프 static 변수는 수명은 프로그램 전체지만 이름은 그 함수 안에서만 보인다.
 *       두 함수가 함께 쓰도록 파일 스코프로 옮기고, static으로 다른 파일에서는 숨긴다.
 */
#include <stdio.h>
#include <stdlib.h>

static unsigned int counter = 0;

void increment(void)
{
    counter++;
    printf("%u ", counter);
}

unsigned int retrieve(void)
{
    return counter;
}

int main(void)
{
    for (int i = 0; i < 5; i++)
    {
        increment();
    }
    printf("\ncurrent: %u\n", retrieve());
    return EXIT_SUCCESS;
}
