李致凱 41443115

作業二

## 解題說明

本題要求我製作出可以執行多項式加法與乘法的程式碼且要運用多載

### 解題策略

1. 使用動態陣列避免固定陣列項數過多問題 可自動擴展
2. 加法利用if去比較是否有同次方項，有就相加沒有就單獨留著個別項 
3. 乘法利用加法為基底，用每個項去互乘最後加在一起即為答案

## 程式實作

以下為主要程式碼：

```cpp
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

```

## 效能分析

### 1. 多項式加法時間複雜度：O(m + n) ，因使用aPos與bPos記錄位置 最多步數為兩值相加
### 2. 空間複雜度：空間複雜度為 O(m + n) 最差狀態需創aPos+bPos的空間(完全無同次方項時)
## 測試與驗證
### 3. 多項式乘法時間複雜度：O(m * n) 因需遍歷所有的mn項
### 4.多項式乘法空間複雜度: O(m * n) 乘法時需一項一項乘後相加 需做m*n步
### 測試案例

| 測試案例 | 輸入參數  | 預期輸出 | 實際輸出 |
|----------|--------------|----------|----------|
| 測試一 加法   | a=x+1 b=x+1      | 2x+2        | 2x+2        |
| 測試二 加法   | a=5x^2 +x  b=x^2+2x      | 6x^2+3x        | 6x^2+3x     |
| 測試三  乘法 | a=x+1 b=x+1     | x^2+2x+1        |  x^2+2x+1     |
| 測試四 乘法  | (5x^2+x)(x^2+2x)    | 5x^4+11x^3+2x^2      | 5x^4+11x^3+2x^2       |
| 測試五 代入   |  6x^2+3x    | 30 | 30 |

### 編譯與執行指令

```shell
$ g++ -std=c++17 -Wall main.cpp -o hw2
$ .\hw2.exe
```

### 結論

1. 程式能正確計算多項式的加法與乘法並帶入數值。  
2. ab各項相乘最後相加=相乘。  
3. 多載輸入輸出的實踐 省略需要而外迴圈帶入與輸出數值

## 申論及開發報告




1. **動態陣列**  
   因使用者輸入的項可長可短 故利用動態陣列做為適配各種情景，當陣列滿時創建2倍大之陣列作為新儲存媒介。
2. **加法原理**  
   利用aPos與bPos即時追蹤當前所在項數，遇到同次方就直接相加，為非常值觀的多項式加法方式
。

3. **封裝**  
  利用Term類別定義常數項與指數的包裝結構，再創建termArray陣列儲存此物件達到儲存非零項的效果，以此完整儲存多項式。

