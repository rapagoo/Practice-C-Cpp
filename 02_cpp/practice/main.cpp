#include <iostream>
#include <string>
using namespace std;

class Animal {
private:
	string name;
	int age;
public:
	Animal(string name, int age) : name(name), age(age) {}
	Animal(const Animal& other) {
		this->name = other.name;
		this->age = other.age;
	}
	virtual ~Animal() {
		cout << "Animal 소멸\n";
	}
	virtual void crying() = 0;
	string getName() const;
	int getAge() const;
	void setName(string s);
	void setAge(int n);
	friend void running(Animal& a);
};

string Animal::getName() const {
	return name;
}
int Animal::getAge() const {
	return age;
}

void Animal::setName(string s) {
	name = s;
}

void Animal::setAge(int n) {
	age = n;
}

void running(Animal& a) {
	cout << a.name << "가 달린다" << endl;
}

class Dog : public Animal {
private:
	string bark;
public:
	Dog(string name, int age, string bark) : Animal(name, age), bark(bark) {}
	Dog(const Dog& other) : Animal(other), bark(other.bark) {}
	~Dog() { cout << "Dog 소멸\n"; }
	string getBark() const;
	void setBark(string b);
	void crying() override;
};

string Dog::getBark() const {
	return bark;
}

void Dog::setBark(string b) {
	bark = b;
}

void Dog::crying() {
	cout << getName() << "는 " << bark << endl;
}

class Cat : public Animal {
private:
	string bark;
public:
	Cat(string name, int age, string bark) : Animal(name, age), bark(bark) {}
	Cat(const Cat& other) : Animal(other), bark(other.bark) {}
	~Cat() { cout << "Cat 소멸\n"; }
	string getBark() const;
	void setBark(string b);
	void crying() override;
};

string Cat::getBark() const {
	return bark;
}

void Cat::setBark(string b) {
	bark = b;
}

void Cat::crying() {
	cout << getName() << "는 " << bark << endl;
}

void run(Animal* pAnimal) {
	running(*pAnimal);
	pAnimal->crying();
}

int main() {
	cout << "--추상클래스와 파생 클래스 구현--\n";
	Dog* dog = new Dog("강아지", 4, "멍멍");
	Cat* cat = new Cat("고양이", 2, "야옹");

	cout << "--매개 변수의 다형성 구현--\n";
	run(dog);
	run(cat);

	cout << "\n--복사생성자 직접 구현--\n";
	Dog copyDog(*dog);
	cout << copyDog.getName() << endl;
	cout << copyDog.getAge() << endl;
	cout << copyDog.getBark() << endl;

	cout << "\n--소멸자실행--\n";
	delete dog;
	delete cat;
	return 0;
}