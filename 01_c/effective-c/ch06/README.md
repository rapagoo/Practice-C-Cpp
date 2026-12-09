# Chapter 6 — Dynamically Allocated Memory

『Effective C』 2판 챕터 6 연습문제 풀이입니다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_closedir_uaf.c](ex1_closedir_uaf.c) | Listing 6-4(`closedir`)의 use-after-free 고치기 | 댕글링 포인터, 해제 전에 필요한 값 꺼내 두기 |
| [ex2_usage_bugs.c](ex2_usage_bugs.c) | Listing 6-9를 입력을 바꿔 가며 테스트해서 메모리 관리 결함 찾기 (**찾기만 하고 고치지 않음**) | double free, 힙 버퍼 오버플로, 반환값 검사, 할당/해제 책임 |

## 연습문제 1: use-after-free

```c
// 원본 (Listing 6-4와 같은 순서)        // 수정본
free(dirp->d_buf);                      int fd = dirp->d_fd;
free(dirp);                             free(dirp->d_buf);
return close(dirp->d_fd);  // 해제 후 접근  free(dirp);
                                        return close(fd);
```

실제 `DIR`은 내부가 공개되어 있지 않아서 같은 모양의 `my_dir` 구조체로 재현했다. `-DSHOW_BUG`로 빌드하면 원본 순서가 된다.

```
$ gcc -std=c2x -Wall -Wextra -g -DSHOW_BUG -fsanitize=address ex1_closedir_uaf.c -o ex1_bug
warning: pointer 'dirp' used after 'free' [-Wuse-after-free]

$ ./ex1_bug
ERROR: AddressSanitizer: heap-use-after-free
READ of size 4 ...
    #0 in my_closedir ex1_closedir_uaf.c:49      ← close(dirp->d_fd)
freed by thread T0 here:
    #1 in my_closedir ex1_closedir_uaf.c:48      ← free(dirp)

$ ./ex1_closedir_uaf          # 수정본
my_closedir returned 0
```

## 연습문제 2: 찾은 버그

책은 dmalloc을 쓰라고 하지만, 저자도 AddressSanitizer나 Valgrind가 있으면 더 낫다고 해서 ASan으로 테스트했다.

| # | 버그 | 드러나는 입력 |
|---|---|---|
| 1 | `malloc` 반환값 미검사 → 실패하면 `sprintf`가 null에 씀 | 메모리 부족 (데스크톱에서는 재현 어려움, MCU처럼 힙이 작으면 현실적) |
| 2 | `sprintf` 크기 검사 없음 → 힙 버퍼 오버플로 | `USER`가 22글자 이상 |
| 3 | `getenv` 반환값 미검사 → `%s`에 null (미정의 동작) | `USER`가 없는 환경 (cron, 컨테이너, `env -u USER`) |
| 4 | double free (`usage`와 `main`이 각각 `free`) | **항상** (인자 개수만 틀리면) |
| 5 | (설계) `main`이 할당하고 `usage`가 해제함 | 4번의 근본 원인 |

### 재현

```
# 평소 실행 → BUG 4 (책 본문에 나온 버그)
$ ./ex2_usage_bugs
Sorry ubuntu,
Usage: caesar secret_file keys_file [output_file]
free(): double free detected in tcache 2
Aborted (core dumped)

# USER를 없애고 실행 → BUG 3 (glibc는 친절하게 (null)로 찍어 주지만 표준상 미정의 동작)
$ env -u USER ./ex2_usage_bugs
Sorry (null),
Usage: caesar secret_file keys_file [output_file]
free(): double free detected in tcache 2
Aborted (core dumped)

# USER를 200글자로 → BUG 2 (ASan 빌드)
$ USER=$(python3 -c 'print("A"*200)') ./ex2_usage_bugs_asan
ERROR: AddressSanitizer: heap-buffer-overflow
WRITE of size 259 ...
    #1 in sprintf
    #2 in main ex2_usage_bugs.c:33

# 평소 실행 (ASan 빌드) → BUG 4
$ ./ex2_usage_bugs_asan
ERROR: AddressSanitizer: attempting double-free
    #1 in main ex2_usage_bugs.c:39
```

2번의 길이 계산: 고정 부분이 `"Sorry "`(6) + `",\n"`(2) + 사용법 줄(49) + `"\n"`(1) + `'\0'`(1) = 59바이트라서, 사용자 이름이 21글자까지만 80바이트에 들어간다. 주석의 "less than 80 chars"는 이름이 짧을 때만 맞는 말이다.

### 고친다면 (이번에는 하지 않음)

메시지가 고정 문장 + 사용자 이름 하나뿐이라 버퍼가 필요 없다. `fprintf(stderr, ...)`로 바로 출력하면 1, 2, 4, 5번이 한꺼번에 사라지고, `getenv` 결과를 검사하는 3번만 남는다.

## 배운 점

- **댕글링 포인터는 쓰는 것 자체가 미정의 동작이다:** `free` 뒤의 포인터는 역참조뿐 아니라 어떤 사용도 미정의 동작이다. ASan 없이 실행하면 멀쩡해 보일 수 있어서 더 위험하다. GCC 12부터는 `-Wuse-after-free`가 컴파일 단계에서 잡아 주기도 한다.
- **해제 전에 필요한 값을 꺼내 둔다:** `close`를 먼저 하도록 순서를 바꿔도 맞지만(glibc 방식), 값을 먼저 꺼내 두면 "`free` 뒤에는 `dirp`를 쓰지 않는다"가 코드에 분명히 드러난다.
- **함수 안에서 `ptr = nullptr`은 호출자에게 영향이 없다:** C는 인자를 값으로 복사해서 넘기므로, 함수 안에서 매개변수를 `nullptr`로 바꿔도 호출자의 포인터는 그대로 댕글링 상태다. 그래서 `free`도 스스로 포인터를 null로 만들 수 없고, 호출자가 `d = nullptr;`을 해야 한다.
- **실패하면 null을 돌려주는 함수는 항상 검사한다:** `malloc(80)`처럼 작은 할당도 표준상 실패할 수 있다. 데스크톱에서는 드물지만 힙이 수 KB인 MCU에서는 현실적이다. `getenv`도 변수가 없으면 null을 돌려준다.
- **외부 입력으로 길이가 정해지는 문자열을 고정 크기 버퍼에 넣지 않는다:** 환경 변수는 실행하는 사람이 마음대로 정할 수 있어서, 2번은 단순한 버그가 아니라 보안 취약점이다. `snprintf`로 크기를 제한하거나 필요한 길이를 먼저 계산해야 한다.
- **입력을 바꿔야만 드러나는 버그가 있다:** 평소 터미널에서는 `USER`가 항상 있어서 3번이 안 보였고, 이름이 짧아서 2번도 안 보였다. 문제 문장의 "Try varying inputs"가 이 뜻이다. 반대로 4번은 매번 터져서 다른 버그를 가리므로 먼저 고쳐야 한다.
- **할당과 해제는 같은 곳에서 한다:** `usage`라는 이름만 봐서는 인자를 해제한다는 걸 알 수 없어서 호출자가 또 해제했다. 책의 원칙대로 같은 모듈, 같은 추상화 수준에서 할당하고 해제하면 double free를 구조적으로 막을 수 있다.

## 빌드

```bash
# 연습문제 1 (수정본 / 버그 재현)
gcc -std=c2x -Wall -Wextra -g -fsanitize=address,undefined ex1_closedir_uaf.c -o ex1_closedir_uaf
gcc -std=c2x -Wall -Wextra -g -DSHOW_BUG -fsanitize=address ex1_closedir_uaf.c -o ex1_bug

# 연습문제 2 (일반 빌드 / ASan 빌드)
gcc -std=c2x -Wall -Wextra -g ex2_usage_bugs.c -o ex2_usage_bugs
gcc -std=c2x -Wall -Wextra -g -fsanitize=address ex2_usage_bugs.c -o ex2_usage_bugs_asan
```
