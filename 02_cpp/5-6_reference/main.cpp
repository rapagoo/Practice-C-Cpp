// cpp_test.cpp : 이 파일에는 'main' 함수가 포함됩니다. 거기서 프로그램 실행이 시작되고 종료됩니다.
//

#include <iostream>

class MyClass {
public:
    MyClass() { std::cout << "ctor\n"; }
    MyClass(const MyClass& other) { std::cout << "copy ctor\n"; }
    ~MyClass() { std::cout << "dtor\n"; }
};

MyClass createMyClass() {
    MyClass obj; // 이름 있는 객체
    return obj; // NRVO 적용
}

MyClass createMyClass2() {
    return MyClass(); // RVO 적용
}

MyClass createMyClass3(MyClass m) { // : 복사생성사 O
    return m;
}
int main() {
    std::cout << "--- copy ctor x ---\n";
    MyClass a = createMyClass(); // NRVO : 복사생성사 X

    std::cout << "--- --- ---\n";
    MyClass b = createMyClass2(); // RVO : 복사생성사 X


    MyClass c;
    c = b;                      //대입 : 복사생성자 X

    std::cout << "---copy ctor 0 ---\n";

    MyClass d = c;       // : 복사생성사 O
    MyClass e(d);         // : 복사생성사 O
    MyClass f = createMyClass3(e); // : 복사생성사 O

    return 0;
}
/*
객체 반환 값 최적화는 함수에서 객체를 반환할 때 발생하는 복사 연산을 줄여 성능을 향상시키는 기술입니다.주로 RVO(Return Value Optimization)와 NRVO(Named Return Value Optimization)가 사용됩니다.
RVO(Return Value Optimization) :
    RVO는 함수에서 임시 객체를 반환할 때, 별도의 복사 생성자 호출 없이 호출자의 영역에 직접 객체를 생성하는 최적화 기법입니다.
    예를 들어, C c = get_C(); 와 같이 함수 `get_C()`가 객체 C를 반환할 때, get_C() 내부에서 생성된 임시 객체를 복사하는 대신, c 변수에 직접 객체를 생성하는 방식으로 작동합니다.
    이를 통해 복사 생성자 호출을 생략하여 성능을 향상시킬 수 있습니다.
 NRVO(Named Return Value Optimization) :
    NRVO는 RVO와 유사하지만, 함수 내에서 이름 있는 객체를 반환할 때 적용됩니다.
    예를 들어, C get_C() 함수에서 C obj; 와 같이 이름 있는 객체 obj를 반환할 때, 이 객체를 호출자의 영역에 직접 생성하여 복사를 생략합니다.
    RVO와 마찬가지로 복사 생성자 호출을 줄여 성능 향상을 기대할 수 있습니다.

    위 코드에서 createMyClass 함수는 NRVO에 의해, createMyClass2 함수는 RVO에 의해 복사 생성자 호출을 최소화합니다. 실행 결과를 보면 생성자와 소멸자 호출 횟수를 통해 최적화 효과를 확인할 수 있습니다.
*/
