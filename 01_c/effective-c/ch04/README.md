# Chapter 4 — Expressions and Operators

『Effective C』 2판 챕터 4 내용으로 만든 연습문제 풀이입니다.

> 4장에는 책 연습문제가 없어서, 본문에서 실수하기 쉬운 부분을 골라 직접 만든 문제로 풀었다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_is_odd.c](ex1_is_odd.c) | 책의 `is_odd`(`n % 2 == 1`)가 음수 홀수에서 틀리는 버그 고치기 | 절삭 나눗셈, 나머지의 부호 |
| [ex2_increment_precedence.c](ex2_increment_precedence.c) | Listing 4-3의 `++*p`, `*p++`와 `(*p)++`의 결과 예측하기 | 우선순위, 결합 방향, 전위/후위 증가 |
| [ex3_complement_promotion.c](ex3_complement_promotion.c) | `unsigned char` `0xFF`에 `~`를 하면 음수가 나오는 이유 확인하고 고치기 | 정수 승격, 비트 반전 |
| [ex4_safe_shift.c](ex4_safe_shift.c) | Listing 4-5를 참고해 안전한 왼쪽 시프트 함수 `safe_shl` 만들기 | 시프트의 미정의 동작, `CHAR_BIT` |

## 실행 결과

```
$ ./ex1_is_odd
  3 % 2 =  1  -> is_odd: true
  4 % 2 =  0  -> is_odd: false
 -3 % 2 = -1  -> is_odd: true
 -4 % 2 =  0  -> is_odd: false
  0 % 2 =  0  -> is_odd: false

$ ./ex2_increment_precedence
++*p   : d
  after: a = "dba", *p = d

*q++   : x
  after: b = "xyz", *q = y

(*r)++ : m
  after: c = "nno", *r = n

$ ./ex3_complement_promotion
uc       = 255 (0xFF)
~uc      = -256 (0xFFFFFF00)
fixed    = 0 (0x0)

$ ./ex4_safe_shift
1u <<   0 = 1
1u <<   1 = 2
1u <<  31 = 2147483648
1u <<  32 = error
1u << 100 = error
```

## 배운 점

- **C의 나머지는 피제수의 부호를 따라간다:** C는 0 쪽으로 자르는 절삭 나눗셈이라 `-3 / 2 = -1`, `-3 % 2 = -1`이다. 수학의 "나머지는 항상 0 이상"과 다르다. 그래서 홀수 검사는 `== 1`이 아니라 `!= 0`으로 해야 음수에서도 맞다.
- **`n & 1`도 C23부터는 안전하다:** 예전 표준은 음수 표현 방식(1의 보수 등)을 정하지 않아서 비트 연산 홀수 검사가 음수에서 틀릴 수 있었다. C23부터 2의 보수가 표준이 되어 안전해졌다. 그래도 의도는 `% 2 != 0`이 더 잘 드러난다.
- **후위 `++`는 `*`보다 먼저 붙는다:** `*q++`는 `*(q++)`라서 포인터가 다음 칸으로 이동하지만, 후위라서 이동 전 위치의 값(`x`)을 돌려준다. `++*p`는 `++(*p)`라서 값이 `c` → `d`가 된다. 값을 올리고 싶으면 `(*r)++`처럼 괄호를 쓰는 게 읽기 쉽다.

  | 식 | 해석 | 올라가는 것 | 돌려주는 값 |
  |---|---|---|---|
  | `++*p` | `++(*p)` | 값 | 올린 뒤 |
  | `*q++` | `*(q++)` | 포인터 | 이동 전 위치의 값 |
  | `(*r)++` | 괄호 | 값 | 올리기 전 |

- **`~`는 승격된 폭 전체를 뒤집는다:** `unsigned char` `0xFF`는 연산 전에 `int` `0x000000FF`로 승격되고, `~`가 32비트 전부를 뒤집어 `0xFFFFFF00`(-256)이 된다. `(unsigned char)~uc`, `~uc & 0xFF`처럼 결과를 다시 8비트로 잘라야 한다. MCU 레지스터 마스크를 만들 때 특히 조심해야 하고, 비트 연산은 `uint32_t`처럼 충분히 넓은 unsigned 타입에서 하는 게 좋다.
- **시프트 횟수가 비트 폭 이상이면 미정의 동작이다:** 32비트에서 31칸 시프트는 1이 맨 끝 칸(31번 비트)에 남지만, 32칸이면 완전히 밖으로 밀려난다. C가 이를 0으로 정하지 않은 이유는 CPU마다 결과가 달라서다. x86은 시프트 횟수의 아래 5비트만 써서 `1u << 32`가 사실상 `1u << 0`(= 1)이 되고, ARM 32비트 레지스터 시프트는 실제로 밀어서 0이 된다. 결과를 강제하려면 매번 검사 코드가 필요하므로, C는 미정의 동작으로 두고 프로그래머가 피하게 했다.
- **비트 폭은 하드코딩하지 않는다:** 처음엔 `n >= 32`, 다음엔 `sizeof(unsigned int) * 8`로 썼다. 그런데 `unsigned int`가 16비트인 MCU도 있고, 1바이트가 8비트가 아닌 DSP도 있다. `sizeof(unsigned int) * CHAR_BIT`로 계산해야 이식성이 있다. (C23에서는 `UINT_WIDTH`도 쓸 수 있다.)

## 빌드

```bash
# GCC / Clang (경고 + 미정의 동작 검사)
gcc -std=c2x -Wall -Wextra -Wsign-conversion -fsanitize=address,undefined ex4_safe_shift.c -o ex4_safe_shift

# MSVC
cl ex4_safe_shift.c
```
