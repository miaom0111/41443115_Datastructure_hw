#include <iostream>
#include <cmath>
using namespace std;

template <class T> class Chain;
template <class T> class ChainIterator;
template <class T> class Polynomial;


template <class T>
struct Term {
	T coef;
	int exp;
	Term() {
		this->coef = 0;
		this->exp = -1; 
	}
	Term(T c, int e) {
		this->coef = c;
		this->exp = e;
	}
};
////////////////////////////////////////////////// ChainNode
template <class T>
class ChainNode {
	friend class Chain<T>;
	friend class ChainIterator<T>;
private:
	T data;
	ChainNode<T>* link;
public:
	ChainNode() {
		this->link = 0;
	}
	ChainNode(const T& data) {
		this->data = data;
		this->link = 0;
	}
	ChainNode(const T& data, ChainNode<T>* link) {
		this->data = data;
		this->link = link;
	}
};

////////////////////////////////////////////////// ChainIterator
template <class T>
class ChainIterator {
private:
	ChainNode<T>* current;
public:
	ChainIterator(ChainNode<T>* startNode = 0) {
		this->current = startNode;
	}

	T& operator*() const {
		return current->data;
	}
	T* operator->() const {
		return &current->data;
	}

	// 前置 ++it
	ChainIterator& operator++() {
		current = current->link;
		return *this;
	}
	// 後置 it++
	ChainIterator operator++(int) {
		ChainIterator old = *this;
		current = current->link;
		return old;
	}

	bool operator!=(const ChainIterator& right) const {
		return current != right.current;
	}
	bool operator==(const ChainIterator& right) const {
		return current == right.current;
	}
};

////////////////////////////////////////////////// Chain (Circular List with Header + Available List)
template <class T>
class Chain {
private:
	ChainNode<T>* head;        
	ChainNode<T>* last;          
	static ChainNode<T>* av;     


	ChainNode<T>* GetNode(const T& data, ChainNode<T>* link = 0) {
		ChainNode<T>* x;
		if (av != 0) {
			x = av;
			av = av->link;
			x->data = data;
			x->link = link;
		}
		else {
			x = new ChainNode<T>(data, link);
		}
		return x;
	}

	
	void RetNode(ChainNode<T>*& x) {
		x->link = av;
		av = x;
		x = 0;
	}
public:
	typedef ChainIterator<T> iterator;

	Chain() {
		head = GetNode(T(), 0);
		head->link = head; 
		last = head;
	}

	~Chain() {
		Clear();
		RetNode(head);
	}

	
	void Clear() {
		if (head->link != head) {
			last->link = av;
			av = head->link;
			head->link = head;
			last = head;
		}
	}

	
	void InsertBack(const T& value) {
		ChainNode<T>* newNode = GetNode(value, head);
		last->link = newNode;
		last = newNode;
	}

	int IsEmpty() const {
		if (head->link == head) return 1;
		else return 0;
	}

	iterator Begin() const {
		return iterator(head->link);
	}
	iterator End() const {
		return iterator(head);
	}
};
template <class T>
ChainNode<T>* Chain<T>::av = 0;
////////////////////////////////////////////////// Polynomial
template <class T>
class Polynomial {
private:
	Chain<Term<T>> poly;
public:
	Polynomial() {}
	Polynomial(const Polynomial<T>& a) {
		typename Chain<Term<T>>::iterator it = a.poly.Begin();
		typename Chain<Term<T>>::iterator end = a.poly.End();
		while (it != end) {
			poly.InsertBack(*it);
			++it;
		}
	}
	//Assignment Operator
	const Polynomial<T>& operator=(const Polynomial<T>& a) {
		if (this == &a) return *this;
		poly.Clear();
		typename Chain<Term<T>>::iterator it = a.poly.Begin();
		typename Chain<Term<T>>::iterator end = a.poly.End();
		while (it != end) {
			poly.InsertBack(*it);
			++it;
		}
		return *this;
	}
	~Polynomial() {
		poly.Clear();
	}
	friend istream& operator>>(istream& is, Polynomial<T>& x) {
		x.poly.Clear();
		int n;
		is >> n;
		for (int i = 0; i < n; i++) {
			T c;
			int e;
			is >> c >> e;
			if (c != 0) {
				x.poly.InsertBack(Term<T>(c, e));
			}
		}
		return is;
	}

	
	friend ostream& operator<<(ostream& os, const Polynomial<T>& x) {
		int count = 0;
		typename Chain<Term<T>>::iterator it = x.poly.Begin();
		typename Chain<Term<T>>::iterator end = x.poly.End();
		while (it != end) {
			count++;
			++it;
		}

		os << count;
		it = x.poly.Begin();
		while (it != end) {
			os << " " << it->coef << " " << it->exp;
			++it;
		}
		return os;
	}


	Polynomial<T> operator+(const Polynomial<T>& b) const {
		Polynomial<T> result;
		typename Chain<Term<T>>::iterator ai = poly.Begin();
		typename Chain<Term<T>>::iterator aEnd = poly.End();
		typename Chain<Term<T>>::iterator bi = b.poly.Begin();
		typename Chain<Term<T>>::iterator bEnd = b.poly.End();

		while (ai != aEnd && bi != bEnd) {
			if (ai->exp == bi->exp) {
				T sum = ai->coef + bi->coef;
				if (sum != 0) {
					result.poly.InsertBack(Term<T>(sum, ai->exp));
				}
				++ai;
				++bi;
			}
			else if (ai->exp > bi->exp) {
				result.poly.InsertBack(*ai);
				++ai;
			}
			else {
				result.poly.InsertBack(*bi);
				++bi;
			}
		}

		while (ai != aEnd) {
			result.poly.InsertBack(*ai);
			++ai;
		}
		while (bi != bEnd) {
			result.poly.InsertBack(*bi);
			++bi;
		}
		return result;
	}


	Polynomial<T> operator-(const Polynomial<T>& b) const {
		Polynomial<T> result;
		typename Chain<Term<T>>::iterator ai = poly.Begin();
		typename Chain<Term<T>>::iterator aEnd = poly.End();
		typename Chain<Term<T>>::iterator bi = b.poly.Begin();
		typename Chain<Term<T>>::iterator bEnd = b.poly.End();

		while (ai != aEnd && bi != bEnd) {
			if (ai->exp == bi->exp) {
				T diff = ai->coef - bi->coef;
				if (diff != 0) {
					result.poly.InsertBack(Term<T>(diff, ai->exp));
				}
				++ai;
				++bi;
			}
			else if (ai->exp > bi->exp) {
				result.poly.InsertBack(*ai);
				++ai;
			}
			else {
				result.poly.InsertBack(Term<T>(-bi->coef, bi->exp));
				++bi;
			}
		}

		while (ai != aEnd) {
			result.poly.InsertBack(*ai);
			++ai;
		}
		while (bi != bEnd) {
			result.poly.InsertBack(Term<T>(-bi->coef, bi->exp));
			++bi;
		}
		return result;
	}


	Polynomial<T> operator*(const Polynomial<T>& b) const {
		Polynomial<T> result;
		typename Chain<Term<T>>::iterator ai = poly.Begin();
		typename Chain<Term<T>>::iterator aEnd = poly.End();

		while (ai != aEnd) {
			Polynomial<T> temp;
			typename Chain<Term<T>>::iterator bi = b.poly.Begin();
			typename Chain<Term<T>>::iterator bEnd = b.poly.End();
			while (bi != bEnd) {
				T c = ai->coef * bi->coef;
				int e = ai->exp + bi->exp;
				if (c != 0) {
					temp.poly.InsertBack(Term<T>(c, e));
				}
				++bi;
			}
			result = result + temp;
			++ai;
		}
		return result;
	}


	float Evaluate(float x) const {
		float sum = 0.0f;
		typename Chain<Term<T>>::iterator it = poly.Begin();
		typename Chain<Term<T>>::iterator end = poly.End();
		while (it != end) {
			sum += it->coef * pow(x, it->exp);
			++it;
		}
		return sum;
	}
};

////////////////////////////////////////////////// main
int main() {
	
	Chain<int> x;
	x.InsertBack(10);
	x.InsertBack(20);
	x.InsertBack(30);
	cout << "ChainIterator 測試:";
	Chain<int>::iterator xHere = x.Begin();
	Chain<int>::iterator xEnd = x.End();
	while (xHere != xEnd) {
		cout << *xHere << " ";
		++xHere;
	}
	cout << "\n\n";

	Polynomial<int> A, B;
	while (true) {
		cout << "1.輸入A\n"
			<< "2.輸入B\n"
			<< "3.輸出A與B\n"
			<< "4.A+B\n"
			<< "5.A-B\n"
			<< "6.A*B\n"
			<< "7.代入x求 A(x)\n"
			<< "8.測試 Copy Constructor 與 Assignment\n"
			<< "0.Exit\n"
			<< "請選擇功能: ";
		int func;
		cin >> func;

		if (func == 1) {
			cout << "請輸入A 格式: 項數 係數1 指數1 係數2 指數2 以此類推:\n";
			cin >> A;
		}
		else if (func == 2) {
			cout << "請輸入B 格式:項數 係數1 指數1 係數2 指數2 以此類推:\n";
			cin >> B;
		}
		else if (func == 3) {
			cout << "A=" << A << endl;
			cout << "B=" << B << endl;
		}
		else if (func == 4) {
			cout << "A+B =" << (A + B) << endl;
		}
		else if (func == 5) {
			cout << "A-B =" << (A - B) << endl;
		}
		else if (func == 6) {
			cout << "A*B =" << (A * B) << endl;
		}
		else if (func == 7) {
			float val;
			cout << "請輸入x(浮點數):";
			cin >> val;
			cout << "A(" <<val<< ")=" << A.Evaluate(val) << endl;
		}
		else if (func == 8) {
			Polynomial<int> C(A); 
			Polynomial<int> D;
			D = B;                
			cout << "C (從A複製) =" <<C<< endl;
			cout << "D (從B分配) =" <<D<< endl;
		}
		else if (func == 0) {
			return 0;
		}
		cout << endl;
	}
}