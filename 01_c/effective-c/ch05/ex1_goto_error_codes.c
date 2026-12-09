/*
 * Effective C 2nd ed. - Chapter 5, Exercise 1
 * Listing 5-10(goto 체인으로 자원 해제)을 고쳐서
 * 어떤 파일을 열지 못했는지 호출자가 알 수 있게 한다.
 *
 * 핵심: 원본은 실패 지점이 달라도 모두 -1을 반환해서 호출자가 원인을 구분할 수 없다.
 *       실패 종류마다 enum 값을 반환하고, 호출자는 switch로 나눠 처리한다.
 *       반환 타입을 enum으로 두고 default를 빼면 case를 빠뜨렸을 때 -Wswitch가 경고한다.
 */
#include <stdio.h>
#include <stdlib.h>

enum result {
  OK = 0,
  ERR_FILE1,
  ERR_FILE2,
  ERR_OBJ,
};

typedef struct {
  int dummy;
} object_t;  // 교재에 정의가 없어서 임시로 만든 타입

enum result do_something(void) {
  FILE *file1, *file2;
  object_t *obj;
  enum result ret_val = OK;  // 처음엔 성공(0)이라고 가정

  // 자원 1: 첫 번째 파일
  file1 = fopen("a_file", "w");
  if (file1 == nullptr) {
    return ERR_FILE1;  // 아직 아무것도 안 열었으니 정리할 것 없음
  }

  // 자원 2: 두 번째 파일
  file2 = fopen("another_file", "w");
  if (file2 == nullptr) {
    ret_val = ERR_FILE2;
    goto FAIL_FILE2;  // file1만 닫으러 감
  }

  // 자원 3: 동적 메모리
  obj = malloc(sizeof(*obj));
  if (obj == nullptr) {
    ret_val = ERR_OBJ;
    goto FAIL_OBJ;  // file2, file1 닫으러 감
  }

  // ... 여기서 자원들을 사용하는 작업 ...

  // 정상 경로: 전부 역순으로 정리
  free(obj);
FAIL_OBJ:
  fclose(file2);
FAIL_FILE2:
  fclose(file1);
  return ret_val;
}

int main(void) {
  enum result r = do_something();
  switch (r) {
    case OK:
      printf("OK\n");
      break;
    case ERR_FILE1:
      printf("file1 error\n");
      break;
    case ERR_FILE2:
      printf("file2 error\n");
      break;
    case ERR_OBJ:
      printf("obj error\n");
      break;
  }
  return 0;
}
