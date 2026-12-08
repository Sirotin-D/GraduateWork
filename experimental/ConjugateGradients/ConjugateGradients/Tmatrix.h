#pragma once
#ifndef __TMATRIX_H__
#define __TMATRIX_H__

#include <iostream>
#include <cassert>
using namespace std;


template <class ValType>
class TVector {
protected:
	ValType* pVector;
	int size;
public:
	TVector(int s = 10);
	TVector(const TVector& v);
	~TVector();
	int getSize() const { return size; }
	TVector Absolute();
	ValType& operator[](const int index) {
		assert(index >= 0 && index < size);
		return pVector[index];
	}
	TVector& operator=(const TVector& v);
	TVector operator+(const TVector& v);
	TVector operator-(const TVector& v);
	TVector operator*(const ValType& num);
	ValType operator*(const TVector& v);
	bool operator!=(const TVector& v) const;

	friend istream& operator>>(istream& in, const TVector& v) {
		for (int i = 0; i < v.size; i++) {
			in >> pVector[i];
		}
		return in;
	}

	friend ostream& operator<<(ostream& out, const TVector& v) {
		for (int i = 0; i < v.size; i++) {
			out << v.pVector[i] << ' ';
		}
		return out; 
	}

};


template <class ValType>
TVector<ValType>::TVector(int s) {
	size = s;
	pVector = new ValType[size];
	for (int i = 0; i < size; i++) {
		pVector[i] = 0;
	}
}

template <class ValType>
TVector<ValType>::TVector(const TVector& v) {

	delete pVector;
	size = v.size;
	if (v.pVector) {
		pVector = new ValType[size];

		for (int i = 0; i < size; i++) {
			pVector[i] = v.pVector[i];
		}
	}

	else {
		pVector = nullptr;
	}
	
}

template<class ValType>
TVector<ValType>::~TVector() {
	delete[] pVector;
}

template<class ValType>
TVector<ValType> TVector<ValType>::Absolute() {
	TVector res(size);
	for (int i = 0; i < size; i++) {
		res[i] = abs(pVector[i]);
	}
	return res;
}

template <class ValType> // сравнение
bool TVector<ValType>::operator!=(const TVector& v) const
{
	/*bool temp = true;
	if ((Size == v.Size) && (StartIndex == v.StartIndex)) {
		for (int i = 0; i < (Size - StartIndex); i++) {
			if (pVector[i] != v.pVector[i]) { return temp; }
		}
		temp = false;
	}
	return temp;*/
	return !(*this == v);
}

template<class ValType>
TVector<ValType>& TVector<ValType>::operator=(const TVector<ValType>& v) {
	if (this == &v) { return *this; }
	else {
		delete[]pVector;
		size = v.size;
		pVector = new ValType[size];
		for (int i = 0; i < size; i++) {
			pVector[i] = v.pVector[i];
		}
		return *this;
	}
}

template<class ValType>
TVector<ValType> TVector<ValType>::operator+(const TVector<ValType>& v) {
	assert(size == v.size);
	TVector res(size);
	for (int i = 0; i < size; i++) {
		res.pVector[i] = pVector[i] + v.pVector[i];
	}
	return res;
}

template<class ValType>
TVector<ValType> TVector<ValType>::operator-(const TVector<ValType>& v) {
	assert(size == v.size);
	TVector<ValType> res(size);
	for (int i = 0; i < 0; i++) {
		res[i] = pVector[i] - v.pVector[i];
	}
	return res;
}

template <class ValType>
TVector<ValType> TVector<ValType>::operator*(const ValType& num) {
	TVector res(size);
	for (int i = 0; i < size; i++)
	{
		res.pVector[i] = pVector[i] * num;
	}
	return res;
}


template<class ValType>
ValType TVector<ValType>::operator*(const TVector<ValType>& v) {
	ValType res = 0;
	assert(size == v.size);
	for (int i = 0; i < size; i++) {
		res += pVector[i] * v.pVector[i];
	}
	return res;
}


template<class ValType>
class TMatrix: public TVector<TVector<ValType>>{
public:

	TMatrix(int s = 10);
	TMatrix(const TMatrix& mt);
//	TMatrix(const TVector<TVector<ValType>>& mt);
	TMatrix& operator=(const TMatrix& mt);
	TMatrix operator+(const TMatrix& mt);
	TMatrix operator-(const TMatrix& mt);
	TMatrix operator*(const TMatrix& mt);
	TVector<ValType> operator*(const TVector<ValType>& v);

	friend istream& operator>>(istream& in, TMatrix& mt)
	{
		for (int i = 0; i < mt.size; i++) {
			in >> mt.pVector[i];
		}			
		return in;
	}
	friend ostream& operator<<(ostream& out, const TMatrix& mt)
	{
		for (int i = 0; i < mt.size; i++) {
			out << mt.pVector[i] << endl;
		}
		return out;
	}
};


template<class ValType>
TMatrix<ValType>::TMatrix(int s): TVector<TVector<ValType> >(s) {
	for (int i = 0; i < s; i++) {
		TMatrix::pVector[i] = TVector<ValType>(s);
	}
}

template <class ValType>
TMatrix<ValType>::TMatrix(const TMatrix<ValType>& mt) :TVector<TVector<ValType> >(mt) { ; }

template<class ValType>
TMatrix<ValType>& TMatrix<ValType>::operator=(const TMatrix<ValType>& mt) {
	if (TMatrix::pVector == mt.pVector) {
		return *this;
	}
	delete[] TMatrix::pVector;
	TMatrix::size = mt.size;
	TMatrix::pVector = new TVector<ValType>[TMatrix::size];
	for (int i = 0; i < TMatrix::size; i++) {
		TMatrix::pVector[i] = mt.pVector[i];
	}
	return *this;
}

template<class ValType>
TMatrix<ValType> TMatrix<ValType>::operator+(const TMatrix<ValType>& mt) {
	TMatrix res(mt);
	if (TMatrix::size != mt.size) { throw - 1; }

	for (int i = 0; i < TMatrix::size; i++) {
		res.pVector[i] = TMatrix::pVector[i] + mt.pVector[i];
	}
	return res;
}

template <class ValType>
TMatrix<ValType>  TMatrix<ValType>::operator- (const TMatrix<ValType>& mt)
{
	return TVector<TVector<ValType> >::operator-(mt);
}

template <class ValType>
TMatrix<ValType>  TMatrix<ValType>::operator* (const TMatrix<ValType>& mt)
{
	int count = 0;
	TMatrix res(TMatrix::size);
	for (int i = 0; i < TMatrix::size; i++)
	{
		for (int j = 0; j < TMatrix::size; j++)
		{
			for (int t = 0; t < TMatrix::size; t++)
			{
				res[i][j] += TMatrix::pVector[i][t] * mt.pVector[t][j];
			}
		}
	}
	return res;
}


template <class ValType>
TVector<ValType>  TMatrix<ValType>::operator* (const TVector<ValType>& v)
{
	TVector<ValType> res(TMatrix::size);
	for (int i = 0; i < TMatrix::size; i++)
	{
		res[i] = TMatrix::pVector[i] * v;
	}
	return res;
}





#endif