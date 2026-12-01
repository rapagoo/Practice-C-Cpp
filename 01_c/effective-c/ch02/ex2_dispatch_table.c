/*
 * Effective C 2nd ed. - Chapter 2, Exercise 2
 * 함수 포인터 3개짜리 배열을 선언하고, 인자로 받은 인덱스에 맞는 함수를 호출한다.
 *
 * 핵심: 같은 모양(void(void))의 함수 주소를 배열에 담아 숫자로 골라 호출하는 디스패치 테이블.
 *       배열을 읽기 "전에" 인덱스 범위를 검사해야 한다.
 */
#include <stdio.h>
#include <stdlib.h>

static void printZero(void)
{
    printf("Zero\n");
}

static void printOne(void)
{
    printf("One\n");
}

static void printTwo(void)
{
    printf("Two\n");
}

typedef void (*func_t)(void);

static func_t arr[] = {printZero, printOne, printTwo};

void call_by_index(size_t index)
{
    /* 처음엔 if (arr[index] == NULL)로 검사했는데, 이건 arr[5]를 이미 읽은 뒤의 비교라
       배열 범위 밖 읽기(미정의 동작)였다. 원소 개수와 먼저 비교하도록 수정. */
    if (index >= sizeof(arr) / sizeof(arr[0]))
    {
        printf("invalid index: %zu\n", index);
        return;
    }

    arr[index]();
}

int main(void)
{
    call_by_index(0);
    call_by_index(1);
    call_by_index(2);
    call_by_index(5);
    return EXIT_SUCCESS;
}
