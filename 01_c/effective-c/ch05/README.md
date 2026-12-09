# Chapter 5 — Control Flow

『Effective C』 2판 챕터 5 연습문제 풀이입니다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_goto_error_codes.c](ex1_goto_error_codes.c) | Listing 5-10을 고쳐서 어떤 파일을 열지 못했는지 호출자가 알 수 있게 하기 | goto 정리 체인, enum 반환값, `switch`, `-Wswitch` |
| [ex2_abs_check.c](ex2_abs_check.c) | Listing 5-13의 `absolute_value`에 남은 버그 고치기 — 방법 1: `INT_MIN`을 미리 검사 | 부호 있는 오버플로(UB), CERT INT32-C, 센티널 값 |
| [ex2_abs_unsigned.c](ex2_abs_unsigned.c) | 같은 문제 — 방법 3: `unsigned int`로 반환 | 부호 없는 모듈로 연산, 변환 순서, `-Wtype-limits` |

## 실행 결과

실패 경로마다 코드를 바꿔서 하나씩 실행했다. (`fopen` 경로를 없는 폴더 `no_such_dir/...`로 바꾸거나 `malloc` 결과를 `nullptr`로 바꿈)

```
$ ./ex1_goto_error_codes         # 정상
OK
$ ./ex1_goto_error_codes         # file1 경로를 no_such_dir/a_file로
file1 error
$ ./ex1_goto_error_codes         # file2 경로를 no_such_dir/another_file로
file2 error
$ ./ex1_goto_error_codes         # obj = nullptr로
obj error
```

`case ERR_OBJ:`를 지우고 컴파일했을 때:

```
warning: enumeration value 'ERR_OBJ' not handled in switch [-Wswitch]
```

원본 `absolute_value`(Listing 5-13)에 `INT_MIN`을 넣었을 때 (`-fsanitize=undefined`):

```
runtime error: negation of -2147483648 cannot be represented in type 'int'; cast to an unsigned type to negate this value to itself
absolute_value(-2147483648) = -2147483648
```

```
$ ./ex2_abs_check
absolute_value(-2147483648) = error
absolute_value(-1) = 1
absolute_value(0) = 0
absolute_value(1) = 1
absolute_value(2147483647) = 2147483647

$ ./ex2_abs_unsigned
absolute_value(-2147483648) = 2147483648
absolute_value(-1) = 1
absolute_value(0) = 0
absolute_value(1) = 1
absolute_value(2147483647) = 2147483647
```

## 배운 점

- **반환값이 모두 같으면 호출자는 원인을 모른다:** 원본은 어디서 실패하든 `-1`을 반환한다. 실패 종류마다 다른 값을 돌려줘야 호출자가 다르게 처리하거나 원인을 출력할 수 있다.
- **정보를 돌려주는 통로는 두 가지다:** 반환값을 종류별로 다르게 하거나, 출력 매개변수(`const char **`)로 실패한 파일 이름을 넘겨줄 수 있다. 호출자가 경우마다 다르게 처리하려면 `switch`로 나누기 쉬운 반환값이 편하다.
- **매직 넘버 대신 enum:** `-1`, `-2` 대신 `ERR_FILE1`처럼 이름을 붙이면 읽기 쉽다. 성공은 C 관례대로 `0`으로 둔다.
- **모든 실패 경로를 하나씩 테스트해야 한다:** 처음 코드는 file1 실패에서 `ret_val`만 바꾸고 `return -1;`을 그대로 둬서, 어떤 case에도 맞지 않아 아무것도 출력되지 않았다. file2만 실험했다면 못 찾았을 버그다.
- **`default:`는 문제를 조용히 삼킬 수 있다:** 반환 타입을 `int`로 두고 `default: break;`를 쓰면 예상 밖의 값이 들어와도 아무 일도 일어나지 않는다. enum 타입으로 받고 `default`를 빼면, case를 빠뜨렸을 때 `-Wswitch`가 경고해 준다.
- **`()` 대신 `(void)`:** C23에서는 같은 뜻이지만, C17 이전에서 `()`는 매개변수를 검사하지 않는다는 뜻이라 습관적으로 `(void)`를 쓴다.
- **`INT_MIN`의 절댓값은 `int`에 들어가지 않는다:** 2의 보수에서 `int` 범위는 `-2147483648 ~ 2147483647`로 음수 쪽이 하나 더 많다. `-INT_MIN`은 부호 있는 오버플로라 미정의 동작이고, x86에서는 보통 음수가 그대로 나온다. 절댓값 함수가 음수를 돌려주는 셈이다. 표준 라이브러리 `abs()`도 이 경우는 미정의 동작이다.
- **정석은 상황에 따라 둘 중 하나다:**

  | | 방법 1: 검사 + 센티널 | 방법 3: `unsigned` 반환 |
  |---|---|---|
  | `INT_MIN` 결과 | 에러 | `2147483648` |
  | 호출자 부담 | 매번 `if (r == ABS_ERROR)` 필요 | 없음 |
  | 검사를 잊으면 | `-1`이 정상 값처럼 흘러감 | 해당 없음 |
  | 주의할 점 | 에러를 알릴 통로 설계 | 결과를 `int`로 받으면 `INT_MIN`에서 다시 문제 (`-Wconversion`) |
  | 쓰는 상황 | `INT_MIN`이 들어오면 안 되는 값일 때 | 크기만 필요할 때 (예: `printf` 구현) |

  방법 1은 저자가 만든 CERT C 규칙(INT32-C, 연산 전에 결과가 표현 가능한지 검사)과 같은 방식이다. 방법 2(`long long` 반환)는 `int` 버전에서는 안전하지만, `long long` 버전에서 같은 문제가 남아 범용 해법은 아니다.
- **센티널은 "정상 결과로 나올 수 없는 값"이어야 한다:** 절댓값은 항상 0 이상이라 `-1`을 에러 표시로 쓸 수 있다. `INT_MIN` 검사는 `a < 0`보다 먼저 해야 `-a`에 도달하지 않는다.
- **변환 다음에 음수화:** 부호 없는 연산은 오버플로가 UB가 아니라 2³²로 나눈 나머지로 정의되어 있다. `-(unsigned)a`는 `2³² - (unsigned)a`라서 `-1 → 1`, `INT_MIN → 2147483648`이 된다. 반면 `(unsigned)(-a)`는 괄호 안의 `-a`가 `int`에서 먼저 실행되므로 여전히 UB다.
- **`unsigned < 0`은 항상 거짓:** 처음엔 `unsigned int val = (unsigned)a;`로 바꾼 뒤 `if (val < 0)`을 검사해서 음수가 그대로 반환됐다. 부호 검사는 부호 정보가 남아 있는 원래의 `a`로 해야 한다. `-Wextra`의 `-Wtype-limits`가 이런 비교를 경고해 준다.

## 빌드

```bash
# GCC 13 이상 (nullptr는 C23 키워드라 -std=c2x 필요)
gcc -std=c2x -Wall -Wextra -fsanitize=address,undefined ex1_goto_error_codes.c -o ex1_goto_error_codes

# 연습문제 2는 -Wconversion까지 켜서 부호 변환 경고도 확인
gcc -std=c2x -Wall -Wextra -Wconversion -fsanitize=address,undefined ex2_abs_unsigned.c -o ex2_abs_unsigned

# GCC 12 이하라면 nullptr를 NULL로 바꿔서 빌드
```
