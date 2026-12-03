#include<iostream>
#include<cmath>
class Polynomial;
using namespace std;

class Term {
	friend Polynomial;
	friend istream& operator>>(istream& is, Polynomial& p);
	friend ostream& operator<<(ostream& os, const Polynomial& p);
	private:
		float coef;
		int exp;
};

class Polynomial {
	friend istream& operator>>(istream& is, Polynomial& p);
	friend ostream& operator<<(ostream& os, const Polynomial& p);
	private:
		Term* termArray;
		int capacity;
		int terms;
		
	public:
		Polynomial() :capacity(2), terms(0) {
			termArray = new Term[capacity];
		}
		void newTerm(const float theCoef, const int theExp);
		Polynomial Add(const Polynomial& b);
		Polynomial Mult(const Polynomial& b);
		float Eval(float num);
		void output();
		

};

void Polynomial::newTerm(const float theCoef, const int theExp) {
	if (theCoef == 0) return;
	if (terms == capacity) {
		capacity *= 2;
		Term* temp = new Term[capacity];
		copy(termArray, termArray + terms, temp);
		delete[] termArray;
		termArray = temp;
	}
	termArray[terms].coef = theCoef;
	termArray[terms++].exp = theExp;
}
void Polynomial::output() {
	for (int i = 0; i <terms; i++) {
		cout << termArray[i].coef << "^" << termArray[i].exp ;
		if (termArray[i].coef >= 0&&i<terms-1)cout << "+";
		else if(termArray[i].coef < 0 && i < terms - 1) cout << "-";
		
	}
	cout << endl;
}

Polynomial Polynomial::Add(const Polynomial& b) {

	Polynomial c;

	int aPos = 0, bPos = 0;

	while ((aPos < terms) && (bPos < b.terms))
		if (termArray[aPos].exp == b.termArray[bPos].exp) {
			float t = termArray[aPos].coef + b.termArray[bPos].coef;
			if (t) c.newTerm(t, termArray[aPos].exp);
			aPos++; bPos++;
		}
		else if (termArray[aPos].exp < b.termArray[bPos].exp) {
			c.newTerm(b.termArray[bPos].coef, b.termArray[bPos].exp); 
			bPos++;
		}
		else {
			c.newTerm(termArray[aPos].coef, termArray[aPos].exp); 
			aPos++;
		}
	for (; aPos < terms; aPos++)
		c.newTerm(termArray[aPos].coef, termArray[aPos].exp);
	for (; bPos < b.terms; bPos++)
		c.newTerm(b.termArray[bPos].coef, b.termArray[bPos].exp);
	return c;
}

Polynomial Polynomial::Mult(const Polynomial& b) {
	Polynomial c;
	
	 

	for (int aPos = 0; aPos < terms; aPos++) {
		Polynomial tem;
		for (int bPos = 0; bPos < b.terms; bPos++) {
			tem.newTerm(termArray[aPos].coef * b.termArray[bPos].coef, termArray[aPos].exp + b.termArray[bPos].exp);
		}
		c = c.Add(tem);
	}



	return c;
}
float Polynomial::Eval(float num) {
	float sum = 0;
	for (int i = 0; i < terms; i++) {
		sum += termArray[i].coef *(pow( num,termArray[i].exp));
	}
	return sum;
}
istream& operator>>(istream& is, Polynomial& p) {
	int count;
	cout << "請輸入項數:";
	if (!(is >> count) || count <= 0) {
		p.terms = 0;
		return is;
	}
	p.terms = 0;
	cout << "請依序輸入係數次方";
	for (int i = 0; i < count; i++) {
		float c;
		int e;
		is >> c >> e;
		p.newTerm(c, e);
	}
	return is;
}
ostream& operator<<(ostream& os, const Polynomial& p) {
	if (p.terms == 0) {
		os << "0";
		return os;
	}
	for (int i = 0; i < p.terms; i++) {
		float c = p.termArray[i].coef;
		int e = p.termArray[i].exp;

		if (i > 0 && c > 0) os << "+";
		else if (c < 0) {
			os << "-";
			c = -c;
		}

		if (e == 0) os << c;
		else if (e == 1) {
			if (c == 1.0f) os << "x";
			else os << c << "x";
		}
		else {
			if (c == 1.0f) os << "x^" << e;
			else os << c << "x^" << e;
		}
	}
	return os;
}

int main() {
	Polynomial a;
	Polynomial b;
	Polynomial c;
	
	
	
	cout << "請輸入a "<<endl;
	cin >> a;
	 cout << "請輸入b " << endl;
	 cin >> b;
	int f;
	cout << "輸入1為加法 2為乘法 3 為代入a" << endl;
	cin >> f;
	if (f == 1) {
		c=a.Add(b);
		cout << c << endl;
	}
	else if (f == 2) {
		c=a.Mult(b);
		cout << c << endl;
	}
	else if (f == 3) {
		float input;
		cout << "輸入帶入值" << endl;
		cin >> input;
		float ans = a.Eval(input);
		cout <<"ans:" << ans << endl;
	}
	
	
	return 0;
}
