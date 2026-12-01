/*
 * quadratic.h
 *
 *  Created on: 23/11/2026
 *      Author: María Fernanda Zetina Reyes
 *
 */

#ifndef QUADRATIC_H_
#define QUADRATIC_H_

#include <string>
#include <sstream>

template <class Key, class Value>
class Quadratic {
private:
	unsigned int (*func) (const Key);
	unsigned int size;
	unsigned int count;

	Key *keys;
	Key initialValue;
	Value *values;

	long indexOf(const Key) const;

public:
	Quadratic(unsigned int, Key, unsigned int (*f) (const Key));
	~Quadratic();
	bool full() const;
	bool put(Key, Value);
	bool contains(const Key) const;
	Value get(const Key);
	void clear();
	std::string toString() const;
};

template <class Key, class Value>
Quadratic<Key, Value>::Quadratic(unsigned int sze, Key init, unsigned int (*f) (const Key)) {
	size = sze;
	keys = new Key[size];
	initialValue = init;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = init;
	}
	values = new Value[size];
	for (unsigned int i = 0; i < sze; i++) {
		values[i] = 0;
	}

	func = f;
	count = 0;
}

template <class Key, class Value>
Quadratic<Key, Value>::~Quadratic() {
	delete [] keys;
	keys = 0;
	delete [] values;
	values = 0;
	size = 0;
	count = 0;
	func = 0;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::full() const {
	return (count >= size);
}

template <class Key, class Value>
long Quadratic<Key, Value>::indexOf(const Key k) const {
	unsigned int i, start;
	unsigned int j = 0;

	start = func(k) % size;
	while (j < size) {
		i = (start + j * j) % size;
		if (keys[i] == k) {
			return i;
		}
		if (keys[i] == initialValue) {
			return -1;
		}
		j++;
	}
	return -1;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::put(Key k, Value v) {
	unsigned int i, start;
	unsigned int j = 0;
	long pos;

	pos = indexOf(k);
	if (pos != -1) {
		values[pos] = v;
		return true;
	}

	if (full()) {
		return false;
	}

	start = func(k) % size;
	while (j < size) {
		i = (start + j * j) % size;
		if (keys[i] == initialValue) {
			keys[i] = k;
			values[i] = v;
			count++;
			return true;
		}
		j++;
	}
	return false;
}

template <class Key, class Value>
bool Quadratic<Key, Value>::contains(const Key k) const {
	long pos = indexOf(k);
	return (pos != -1);
}

template <class Key, class Value>
Value Quadratic<Key, Value>::get(const Key k) {
	long pos = indexOf(k);
	if (pos != -1) {
		return values[pos];
	}
	return Value(); 
}

template <class Key, class Value>
void Quadratic<Key, Value>::clear() {
	count = 0;
	for (unsigned int i = 0; i < size; i++) {
		keys[i] = initialValue;
	}
}

template <class Key, class Value>
std::string Quadratic<Key, Value>::toString() const {
	std::stringstream aux;

	for (unsigned int i = 0; i < size; i++) {
		if (keys[i] != initialValue) {
			aux << "(" << i << " " << keys[i] << " : " << values[i] << ") ";
		}
	}
	return aux.str();
}

#endif /* QUADRATIC_H_ */