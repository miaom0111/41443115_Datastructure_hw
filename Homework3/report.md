李致凱 41443115 
2026/12/2

作業三

## 解題說明

本次作業要求使用帶標頭節點的環狀鏈結串列來實作一元整數多項式，並依序建立 `ChainNode`、`Chain`、`ChainIterator` 與 `Polynomial` 類別，實作多項式的輸入、輸出、複製、指定數值、解構、加減乘法與代入求值

### 解題策略

1. 依序實作 `Term`、`ChainNode`、`ChainIterator` 與 `Chain`，讓 `Polynomial` 直接透過 `Chain` 和迭代器操作資料
2. `Chain` 採用帶標頭節點的環狀鏈結串列，並多操作一個 `last` 指標，讓尾端插入節點只需要 O(1)
3. 加入 `Available-Space List`，刪除或清空多項式時不直接 `delete`，而是將整串節點接回 `av` 重複利用，讓釋放整條串列的時間降到 O(1)
4. 加法與減法利用兩個 `ChainIterator` 同時執行並比較次方大小；乘法則以加法為底，將各項互乘後累加起來得到結果

## 程式實作

以下為主程式：

```cpp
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
```

## 效能分析

### 1. 多項式加法與減法時間複雜度：O(m + n)，因使用兩個迭代器 `ai` 與 `bi` 各自從頭跑到最後，最多步數為a b多項式項數相加
### 2. 多項式加法與減法空間複雜度：O(m + n)，最差情況為兩多項式完全沒有同次方項，需建立 m + n 個節點
### 3. 多項式乘法時間複雜度：O(m^2 n)（若兩者各有 m, n 項），因外層跑 m 次，每次產生長度 n 的temp多項式並透過加法累加結果
### 4. 多項式乘法空間複雜度：O(m * n)，最差情況下每項相乘皆無同類項，結果最多有 m * n 個節點
### 5. 多項式刪除（解構子）時間複雜度：O(1)，因搭配環狀鏈結串列與 Available-Space List，直接將整條串列接回 `av` 即可，不用逐一 `delete`

## 測試與驗證





| 測試案例 | 輸入參數 | 預期輸出 | 實際輸出 |
|----------|----------|----------|----------|
| 測試一 Iterator | `Chain<int>` 插入 10, 20, 30 | `10 20 30` | `10 20 30` |
| 測試二 加法 | A=`3 3 2 2 1 5 0` B=`2 -3 2 4 0` | `2 2 1 9 0` | `2 2 1 9 0` |
| 測試三 減法 | A=`3 3 2 2 1 5 0` B=`2 -3 2 4 0` | `3 6 2 2 1 1 0` | `3 6 2 2 1 1 0` |
| 測試四 乘法 | A=`3 3 2 2 1 5 0` B=`2 -3 2 4 0` | `5 -9 4 -6 3 -3 2 8 1 20 0` | `5 -9 4 -6 3 -3 2 8 1 20 0` |
| 測試五 代入求值 | A=`3 3 2 2 1 5 0` x = 2 | `21` | `21` |
| 測試六 複製與指派 | `C(A)` `D = B` | C=`3 3 2 2 1 5 0` D=`2 -3 2 4 0` | C=`3 3 2 2 1 5 0` D=`2 -3 2 4 0` |



### 結論

1. 程式能正確運用環狀鏈結串列與迭代器完成多項式的輸入、輸出、加減乘、複製、指派與求值
2. 係數相加或相減為 0 時會自動消去
3. 透過 Available-Space List 回收節點，有效避免頻繁向系統 `new` 與 `delete` 的額外性能開銷

## 申論及開發報告

1. **帶標頭節點的環狀鏈結串列**  
   相比作業二的動態陣列，改用鏈結串列後不需要擔心陣列滿了要重新配置與搬移資料

2. **ChainIterator 迭代器**  
   透過實作 `Begin()`、`End()` 以及 `*`、`->`、`++`、`!=` 等運算子，讓外層的 `Polynomial` 在做加減乘與輸出時，不需要直接碰到內部的 `ChainNode` 指標，程式碼易讀性更好且不易會出錯。

