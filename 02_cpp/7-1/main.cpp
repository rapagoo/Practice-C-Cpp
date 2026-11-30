#include <iostream>
using namespace std;

class Power {
private:
	int kick;
	int punch;
public:
	Power(int kick = 0, int punch = 0) {
		cout << "Power ctor called" << endl;
		this->kick = kick;
		this->punch = punch;
	}
	Power(const Power& other) {
		cout << "Power copy ctor called" << endl;
		this->kick = other.kick;
		this->punch = other.punch;
	}
	~Power() {
		cout << "Power dtor called" << endl;
	}
	int getKick() const {
		return this->kick;
	}
	int getPunch() const {
		return this->punch;
	}
	void setKick(int n) {
		this->kick = n;
	}
	void setPunch(int n) {
		this->punch = n;
	}
	void show() const {
		cout << "Kick: " << this->kick << ", Punch: " << this->punch << endl;
	}
	Power operator+(const Power& op2) const;
	Power operator-(const Power& op2) const;
	bool operator==(const Power& op2) const;
	friend Power operator+(int op1, Power op2);
};


Power Power::operator+(const Power& op2) const{
	return Power(this->kick + op2.kick, this->punch + op2.punch);
}

Power Power::operator-(const Power& op2) const{
	return Power(this->kick - op2.kick, this->punch - op2.punch);
}

bool Power::operator==(const Power& op2) const{
	return (this->kick == op2.kick && this->punch == op2.punch);
}

Power operator+(int op1, Power op2) {
	return Power(op1 + op2.kick, op1 + op2.punch);
}

int main(void) {
	Power a(1, 2);
	Power b(2, 3);
	Power c;
	c = a + b;
	c.show();
	c = a - b;
	c.show();
	a.show();
	b.show();
	if (a == b) cout << "Equal" << endl;
	else cout << "Not equal" << endl;
	b = 2 + a;
	a.show();
	b.show();
	return 0;
}