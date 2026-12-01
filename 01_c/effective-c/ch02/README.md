# Chapter 2 — Objects, Functions, and Types

『Effective C』 2판 챕터 2 연습문제 풀이입니다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_counter.c](ex1_counter.c) | 카운터 예제(Listing 2-11)에 `retrieve` 함수 추가 | 스코프와 수명의 차이, 파일 스코프 `static`(내부 링키지) |
| [ex2_dispatch_table.c](ex2_dispatch_table.c) | 함수 포인터 3개짜리 배열을 만들고 인덱스로 호출 | 함수 포인터, `typedef`, 디스패치 테이블, 범위 검사 |

## 실행 결과

```
$ ./ex1_counter
1 2 3 4 5
current: 5

$ ./ex2_dispatch_table
Zero
One
Two
invalid index: 5
```

## 배운 점

- **스코프와 수명은 다르다:** 함수 안의 `static unsigned int counter`는 프로그램이 끝날 때까지 살아 있지만, 이름은 그 함수 안에서만 보인다. 그래서 `retrieve`에서 쓰려면 파일 스코프로 옮겨야 하고, `static`을 붙이면 다른 `.c` 파일에서는 접근하지 못한다. C++ 클래스의 private 멤버와 getter 같은 모듈 캡슐화 패턴이다.
- **unsigned는 끝까지 일관되게:** `counter`가 `unsigned int`인데 `int`로 반환하거나 `%d`로 출력하면 경고가 난다(`-Wsign-conversion`, `-Wformat`). 반환 타입과 `printf` 형식(`%u`, `size_t`는 `%zu`)까지 맞춰야 한다.
- **NULL 검사는 범위 검사가 아니다:** 처음엔 `if (arr[index] == NULL)`로 막았는데, 이건 `arr[5]`를 먼저 읽은 뒤의 비교라서 미정의 동작이다. 일반 실행에선 우연히 정상 종료했지만 `-fsanitize=address`로 돌리니 `global-buffer-overflow`가 잡혔다. 함수 포인터 배열에서 범위 밖 값을 호출하면 쓰레기 주소로 점프하므로 특히 위험하다.
- **원소 개수는 `sizeof(arr) / sizeof(arr[0])`로:** 숫자 3을 직접 쓰지 않으면 함수를 추가할 때 함수 정의와 배열 초기값 두 곳만 고치면 된다.

## 빌드

```bash
# GCC / Clang (경고 + 메모리 오류 검사)
gcc -std=c2x -Wall -Wextra -Wsign-conversion -fsanitize=address,undefined ex2_dispatch_table.c -o ex2_dispatch_table

# MSVC
cl ex1_counter.c
```
