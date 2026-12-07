# Chapter 3 — Arithmetic Types

『Effective C』 2판 챕터 3 연습문제 풀이입니다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_fp_classification.c](ex1_fp_classification.c) | Listing 3-2의 `show_classification`을 여러 `double` 값으로 호출해 모든 case 실행하기 | `fpclassify`, normal / subnormal / zero / Inf / NaN, `DBL_MIN` |
| [ex2_int_to_float.c](ex2_int_to_float.c) | `int` → `float` 변환에서 정밀도가 손실되는 예 찾기 | `FLT_MANT_DIG`, 유효숫자(가수) 24비트, 반올림 |

## 실행 결과

```
$ ./ex1_fp_classification
1.0 -> normal
INFINITY -> Inf
NAN -> NaN
ZERO -> zero
SUBNORMAL -> subnormal

$ ./ex2_int_to_float
24
int:   16777217
float: 16777216.0
```

## 배운 점

- **`double`에는 평범한 수 말고 다른 종류의 값도 있다:** 0, ±무한대(`INFINITY`), 숫자가 아닌 값(`NAN`), 그리고 0에 아주 가까운 subnormal이 있다. `fpclassify`는 값이 이 중 어떤 종류인지 알려 준다.
- **`DBL_MIN`은 subnormal이 아니다:** 처음에 `DBL_MIN`을 넣었더니 `normal`이 나왔다. `DBL_MIN`은 "정상적으로(normal) 표현할 수 있는 가장 작은 양수"라서 normal 영역의 맨 끝에 있다. subnormal은 0과 `DBL_MIN` 사이에 있으므로 `DBL_MIN / 2`를 넣어야 했다. (C11부터 있는 `DBL_TRUE_MIN`은 subnormal까지 포함한 가장 작은 양수다.)

  ```
  0 ────[ subnormal ]──── DBL_MIN ────[ normal ]────→
  ```

- **`default: "unknown"`은 방어 코드다:** 표준 환경에서 `double` 값은 다섯 분류 중 하나에 반드시 들어가므로 `unknown`은 나오지 않는다. 다만 표준은 구현체가 분류를 추가로 정의하는 것도 허용하므로, 그런 환경에서도 이상한 값을 돌려주지 않도록 `default`를 둔다.
- **float의 유효숫자는 2진수 24자리다:** `FLT_MANT_DIG`는 24다. float는 부호 1 + 지수 8 + 가수 23 = 32비트인데, 정규화된 수의 맨 앞자리는 항상 1이라 저장하지 않는다(숨은 비트). 그래서 실제 정밀도는 24비트다.
- **2²⁴ + 1부터 정밀도가 손실된다:** 2²⁴ = 16777216까지는 모든 정수를 정확히 표현할 수 있다. 하지만 16777217은 2진수로 25자리가 필요해서 마지막 1비트가 버려지고 16777216으로 반올림된다.

  ```
  16777216 = 1 0000 0000 0000 0000 0000 0000
  16777217 = 1 0000 0000 0000 0000 0000 0001   ← 끝자리가 24자리 밖
  ```

- **2²⁴ 이후 float 정수는 징검다리처럼 띄엄띄엄 있다:** 2²⁴ ~ 2²⁵ 구간에서는 표현 가능한 정수가 2 간격으로만 있고, 수가 커질수록 간격이 4, 8, …로 넓어진다. 두 값의 정확히 가운데에 걸리면 짝수 쪽으로 반올림된다.
- **int와 float를 섞어 연산하면 조용히 손실될 수 있다:** usual arithmetic conversions 규칙에 따라 `int`와 `float`를 연산하면 `int`가 `float`로 변환된다. 경고 없이 정밀도가 사라질 수 있으므로 큰 카운터나 밀리초 타임스탬프 같은 값은 `double`(유효숫자 53비트)이나 정수 타입으로 다뤄야 한다.

## 빌드

```bash
# GCC / Clang (경고 + 메모리 오류 검사). fpclassify 등 math.h 사용으로 -lm 추가
gcc -std=c2x -Wall -Wextra -Wsign-conversion -fsanitize=address,undefined ex1_fp_classification.c -o ex1_fp_classification -lm
gcc -std=c2x -Wall -Wextra -Wsign-conversion ex2_int_to_float.c -o ex2_int_to_float

# MSVC
cl ex1_fp_classification.c
```
