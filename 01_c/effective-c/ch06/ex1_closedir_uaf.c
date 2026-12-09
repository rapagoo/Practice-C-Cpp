/*
 * Effective C 2nd ed. - Chapter 6, Exercise 1
 * Listing 6-4(closedir)의 use-after-free 결함을 고친다.
 *
 * 버그: free(dirp) 다음 줄에서 dirp->d_fd를 읽는다. 이때 dirp는 댕글링 포인터이고,
 *       해제된 메모리에 접근하는 것은 미정의 동작이다. (CWE-416, CERT MEM30-C)
 *       ASan 없이 실행하면 멀쩡히 동작하는 것처럼 보일 수 있어서 더 위험하다.
 *
 * 해결: free 전에 필요한 값(d_fd)을 지역 변수로 꺼내 두고, free 뒤에는 dirp를 쓰지 않는다.
 *
 * 실제 DIR은 내부 구조가 공개되어 있지 않고 진짜 closedir와 이름이 겹치므로,
 * 같은 모양의 my_dir 구조체와 my_closedir 함수로 재현했다.
 * 버그 버전을 실행하려면: -DSHOW_BUG -fsanitize=address
 */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>    // open
#include <unistd.h>   // close

typedef struct {
  int d_fd;      // 열린 디렉터리의 파일 디스크립터
  char *d_buf;   // 디렉터리 항목을 읽어 둘 버퍼
} my_dir;

my_dir *my_opendir(const char *path) {
  my_dir *dirp = malloc(sizeof(*dirp));
  if (dirp == nullptr) {
    return nullptr;
  }
  dirp->d_buf = malloc(256);
  if (dirp->d_buf == nullptr) {
    free(dirp);
    return nullptr;
  }
  dirp->d_fd = open(path, O_RDONLY);
  if (dirp->d_fd == -1) {
    free(dirp->d_buf);
    free(dirp);
    return nullptr;
  }
  return dirp;
}

#ifdef SHOW_BUG
// Listing 6-4와 같은 순서 (버그)
int my_closedir(my_dir *dirp) {
  free(dirp->d_buf);
  free(dirp);
  return close(dirp->d_fd);  // dirp는 이미 해제됨 → use-after-free
}
#else
// 수정본: 필요한 값을 먼저 꺼내 두고, free 뒤에는 dirp를 쓰지 않는다
int my_closedir(my_dir *dirp) {
  int fd = dirp->d_fd;
  free(dirp->d_buf);
  free(dirp);
  return close(fd);
}
#endif

int main(void) {
  my_dir *d = my_opendir(".");
  if (d == nullptr) {
    perror("my_opendir");
    return EXIT_FAILURE;
  }

  int r = my_closedir(d);
  d = nullptr;  // 함수 안에서는 호출자의 포인터를 null로 만들 수 없으므로 호출자가 직접 정리
  printf("my_closedir returned %d\n", r);
  return EXIT_SUCCESS;
}
