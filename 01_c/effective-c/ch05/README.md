# Chapter 5 — Control Flow

『Effective C』 2판 챕터 5 연습문제 풀이입니다.

| 파일 | 문제 | 핵심 개념 |
|---|---|---|
| [ex1_goto_error_codes.c](ex1_goto_error_codes.c) | Listing 5-10을 고쳐서 어떤 파일을 열지 못했는지 호출자가 알 수 있게 하기 | goto 정리 체인, enum 반환값, `switch`, `-Wswitch` |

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

## 배운 점

- **반환값이 모두 같으면 호출자는 원인을 모른다:** 원본은 어디서 실패하든 `-1`을 반환한다. 실패 종류마다 다른 값을 돌려줘야 호출자가 다르게 처리하거나 원인을 출력할 수 있다.
- **정보를 돌려주는 통로는 두 가지다:** 반환값을 종류별로 다르게 하거나, 출력 매개변수(`const char **`)로 실패한 파일 이름을 넘겨줄 수 있다. 호출자가 경우마다 다르게 처리하려면 `switch`로 나누기 쉬운 반환값이 편하다.
- **매직 넘버 대신 enum:** `-1`, `-2` 대신 `ERR_FILE1`처럼 이름을 붙이면 읽기 쉽다. 성공은 C 관례대로 `0`으로 둔다.
- **모든 실패 경로를 하나씩 테스트해야 한다:** 처음 코드는 file1 실패에서 `ret_val`만 바꾸고 `return -1;`을 그대로 둬서, 어떤 case에도 맞지 않아 아무것도 출력되지 않았다. file2만 실험했다면 못 찾았을 버그다.
- **`default:`는 문제를 조용히 삼킬 수 있다:** 반환 타입을 `int`로 두고 `default: break;`를 쓰면 예상 밖의 값이 들어와도 아무 일도 일어나지 않는다. enum 타입으로 받고 `default`를 빼면, case를 빠뜨렸을 때 `-Wswitch`가 경고해 준다.
- **`()` 대신 `(void)`:** C23에서는 같은 뜻이지만, C17 이전에서 `()`는 매개변수를 검사하지 않는다는 뜻이라 습관적으로 `(void)`를 쓴다.

## 빌드

```bash
# GCC 13 이상 (nullptr는 C23 키워드라 -std=c2x 필요)
gcc -std=c2x -Wall -Wextra -fsanitize=address,undefined ex1_goto_error_codes.c -o ex1_goto_error_codes

# GCC 12 이하라면 nullptr를 NULL로 바꿔서 빌드
```
