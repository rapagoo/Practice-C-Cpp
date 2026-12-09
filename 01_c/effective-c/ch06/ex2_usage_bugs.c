/*
 * Effective C 2nd ed. - Chapter 6, Exercise 2
 * Listing 6-9를 입력을 바꿔 가며 테스트해서 메모리 관리 결함을 찾는다.
 *
 * 이 파일은 일부러 고치지 않았다. 찾은 버그마다 BUG 번호 주석을 달았다.
 * (책의 dmalloc용 #ifdef 부분만 뺐다. dmalloc 대신 AddressSanitizer로 테스트함)
 *
 *   BUG 1: malloc 반환값을 검사하지 않음
 *   BUG 2: sprintf가 버퍼 크기를 검사하지 않음 → USER가 길면 힙 버퍼 오버플로
 *   BUG 3: getenv 반환값을 검사하지 않음 → USER가 없으면 %s에 null (미정의 동작)
 *   BUG 4: double free → usage와 main이 같은 메모리를 각각 해제
 *   BUG 5: (설계) 할당한 쪽(main)과 해제하는 쪽(usage)이 다름 → BUG 4의 원인
 *
 * 재현 방법은 README.md 참고.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void usage(char *msg) {
  fprintf(stderr, "%s", msg);
  free(msg);  // BUG 5: 자기가 할당하지 않은 메모리를 해제함
  return;
}

int main(int argc, char *argv[]) {
  (void)argv;  // 생략된 부분(--snip--)에서 쓰는 인자
  if (argc != 3 && argc != 4) {
    // the error message is less than 80 chars
    // ↑ 고정 부분이 '\0' 포함 59바이트라 USER가 21글자 이하일 때만 참
    char *errmsg = (char *)malloc(80);
    // BUG 1: errmsg가 nullptr인지 검사하지 않음 → 실패하면 sprintf가 null에 씀
    sprintf(
      errmsg,  // BUG 2: 크기 검사 없음 → USER가 22글자 이상이면 80바이트를 넘어 씀
      "Sorry %s,\nUsage: caesar secret_file keys_file [output_file]\n",
      getenv("USER")  // BUG 3: USER가 없으면 null → %s에 null은 미정의 동작
    );
    usage(errmsg);
    free(errmsg);  // BUG 4: usage에서 이미 해제함 → double free
    return EXIT_FAILURE;
  }
  // --snip--
  return EXIT_SUCCESS;
}
