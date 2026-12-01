# Practice-C-Cpp

온디바이스AI SW개발 과정의 **C / C++ 언어 실습 코드**입니다. (2026.08 ~ 11)

- 환경: Windows, MSVC (Visual Studio / CMake), VS Code
- C: 비트 연산, 엔디언, 포인터, 임베디드식 계층 구조(app / cli / hw driver)
- C++: 클래스, 생성자·소멸자, 포인터와 동적 할당, 참조, 함수 중복, static, 상속, 가상 함수

> KCCI 수업 실습과 『명품 C++ Programming』 장별 예제를 따라 작성한 코드가 바탕입니다. 01_c는 기존 `msvc-project` 리포의 커밋 기록을 그대로 가져왔습니다.
> 과정 이후에는 『Effective C』 2판을 독학하며 장별 연습문제 풀이를 `01_c/effective-c`에 이어서 정리하고 있습니다.

## 실습 목록

| 폴더 | 내용 | 핵심 개념 |
|---|---|---|
| [01_c/basics](01_c/basics) | 계산기, 소수, 로또, swap, 함수 합, 비트 연산, 엔디언 판별·변환 | 포인터로 값 바꾸기, 비트 마스크, `uint32_t` 바이트 순서 |
| [01_c/redpill](01_c/redpill) | RGB565 픽셀을 비트 마스크로 R·G·B 8비트 값으로 풀기 | `&`, `>>`, `<<`로 비트 필드 다루기 |
| [01_c/uart_cli](01_c/uart_cli) | Windows 콘솔을 UART처럼 감싼 드라이버 위에 명령어 CLI 만들기: 링 버퍼 수신, 백스페이스, Ctrl+C 처리, `cliAdd()`로 명령 등록 | app / cli / hw 계층 분리, 함수 포인터 테이블, CMake |
| [01_c/effective-c](01_c/effective-c) | 『Effective C』 2판 장별 연습문제 풀이 ([ch02](01_c/effective-c/ch02): static 카운터, 함수 포인터 디스패치 테이블, `setjmp`와 `volatile`) | 스코프와 수명, 내부 링키지, 함수 포인터, 범위 검사와 미정의 동작, `volatile`과 최적화 |
| [02_cpp](02_cpp) | 명품 C++ 장 번호별 예제 (`2-1` ~ `10-1`), `practice/`는 상속과 가상 함수 연습 | 클래스, `new`/`delete`, 참조, 상속, 다형성, 템플릿 |

`01_c/uart_cli`의 `app / cli / hw/driver` 구조는 바로 다음 주 STM32 실습([Practice-Firmware](https://github.com/rapagoo/Practice-Firmware)의 `MyApp/ap`, `MyApp/hw`)에 그대로 이어졌습니다.

## 빌드

```bash
# UART CLI (CMake + MSVC)
cd 01_c/uart_cli
cmake -B build && cmake --build build

# 예제 빌드 (폴더 안의 .c/.cpp를 함께 컴파일)
cl 01_c/basics/endian.c
cl /EHsc 02_cpp/3-1_class/*.cpp
```

## 배운 점

- **하드웨어 없이도 계층을 먼저 잡을 수 있다:** 콘솔 입력을 `uartRead` 뒤에 숨겨 두니, CLI 코드는 입력이 키보드인지 실제 UART인지 몰라도 됐습니다. 덕분에 STM32로 옮길 때 드라이버만 바꾸면 됐습니다.
- **비트 연산은 마스크와 시프트를 그림으로 그려 보면 쉽다:** RGB565 분해와 엔디언 변환을 직접 해 보며, 센서 레지스터 값을 읽는 펌웨어 코드가 같은 원리라는 것을 확인했습니다.
