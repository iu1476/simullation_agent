#ifndef omuVarray_T
#define omuVarray_T

#include <omuVarray.h>
#include <stdlib.h>

template<class T>
omuVarray<T>::omuVarray()
{
	initial_size = 16;
	growth_ratio = 2.0;
	length = 0;
	size = 16;
	data = static_cast<T*>(malloc(sizeof(T) * 16));
}

template<class T>
omuVarray<T>::omuVarray(int initial_size, double grow_ratio)
{
	this->initial_size = initial_size;
	this->growth_ratio = grow_ratio;
	length = 0;
	size = initial_size;
	data = static_cast<T*>(malloc(sizeof(T) * initial_size));
}

template<class T>
omuVarray<T>::~omuVarray()
{
	length = 0;
	size = 0;
	free(data);
	data = 0;
}

template<class T>
T& omuVarray<T>::operator[](int i)
{
	if (i == length)
		Add(voidvalue);

	return *(data + i);
}

template<class T>
T omuVarray<T>::operator[](int i) const
{
	return data[i];
}

template<class T>
T omuVarray<T>::Pop(void)
{
	if (!length)
		return voidvalue;

	length--;

	return data[length];
}

template<class T>
bool omuVarray<T>::Get(int i, T* vp) const
{
	if (i < 0 || i >= length)
		return false;

	if (vp)
		*vp = data[i];

	return true;
}

template<class T>
bool omuVarray<T>::Set(int i, T v)
{
	if (i < 0 || i >= length)
		return false;

	data[i] = v;

	return true;
}
template<class T>
bool omuVarray<T>::Add(T v)
{
	bool result = false;

	if (length + 1 < size || Grow())
	{
		data[length++] = v;
		result = true;
	}

	return result;
}

template<class T>
bool omuVarray<T>::Insert(int i, T v)
{
	if (i < 0 || i > length)
		return false;

	if (i == length)
		return Add(v);

	if (!Add(v))
		return false;

	for (int j = length - 1; j > i; data[j + 1] = data[j])
		--j;

	data[i] = v;

	return true;
}

template<class T>
bool omuVarray<T>::Remove(int i, T* vp)
{

	if (i < 0 || i >= length)
		return false;

	if (i == length - 1)
	{
		T value = Pop();
		if (vp)
			*vp = value;
	}
	else
	{
		if (vp)
			*vp = data[i];

		for (int j = i; j < length - 1; ++j)
		{
			data[j] = data[j + 1];
		}
		--length;
	}

	return true;
}

template<class T>
void omuVarray<T>::ClearAll()
{
	length = 0;
}

template<class T>
int omuVarray<T>::FindFirst(T const& v) const
{
	for (int i = 0; i < length; ++i)
	{
		if (data[i] == v)
			return i;
	}

	return length;
}

template<class T>
int omuVarray<T>::FindLast(T const& v) const
{
	for (int i = length - 1; i >= 0; --i)
	{
		if (data[i] == v)
			return i;
	}
	return length;
}

template<class T>
T* omuVarray<T>::GetAll(void) const
{
	if (!length)
		return 0;

	T* result = static_cast<T*>(malloc(sizeof(T) * length));
	for (int i = 0; i < length; ++i)
	{
		result[i] = data[i];
	}

	return result;
}

template<class T>
const T* omuVarray<T>::ConstGetAll() const
{
	return data;
}

template<class T>
bool omuVarray<T>::SetSize(int size_in)
{
	if (size_in > size)
	{
		T* newData = static_cast<T*>(malloc(sizeof(T) * size_in));
		if (!newData)
			return false;

		for (int i = 0; i < length; ++i)
			newData[i] = data[i];

		free(data);
		data = newData;
		size = size_in;
		return true;
	}
	return false;
}

template<class T>
bool omuVarray<T>::Grow(void)
{
	int newSize = size * growth_ratio;
	if (newSize <= size)
		newSize = size + 1;

	T* newData = static_cast<T*>(malloc(sizeof(T) * newSize));
	if (!newData)
		return false;

	for (int i = 0; i < length; ++i)
		newData[i] = data[i];

	free(data);
	data = newData;
	size = newSize;
	return true;
}

#endif // !omuVarray_T