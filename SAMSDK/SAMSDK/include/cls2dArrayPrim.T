#ifndef cls2dArrayPrim_T
#define cls2dArrayPrim_T

#include <cls2dArrayPrim.h>

template <class V>
cls2dArrayPrim<V>::cls2dArrayPrim()
{

}

template <class V>
cls2dArrayPrim<V>::cls2dArrayPrim(const cls2dArrayPrim<V>& source)
{

}

template <class V>
cls2dArrayPrim<V>::cls2dArrayPrim(const clsReadVisitor& rv)
{

}

template <class V>
cls2dArrayPrim<V>::~cls2dArrayPrim()
{
	// todo
}

template <class V>
cls2dArrayPrim<V>& cls2dArrayPrim<V>::operator= (const cls2dArrayPrim<V>& source)
{
	// todo
	return *this;
}


template <class V>
void cls2dArrayPrim<V>::DBWrite(const clsWriteVisitor& rv) const
{
	// todo
}


template <class V>
void* cls2dArrayPrim<V>::Ctor(clsReadVisitor& rv)
{
	return new cls2dArrayPrim<V>(rv);
}

template <class V>
void cls2dArrayPrim<V>::Append(const V& item)
{
	// todo
}

template <class V>
void cls2dArrayPrim<V>::AppendBlock(const V* data, int len)
{
	// todo
}

template <class V>
const V& cls2dArrayPrim<V>::ConstGet(int row, int column) const
{
	// todo
}

template <class V>
V& cls2dArrayPrim<V>::Get(int row, int column)
{
	// todo
}


template <class V>
void cls2dArrayPrim<V>::Release() const
{
	// todo
}

template <class V>
void cls2dArrayPrim<V>::Prune(int index)
{
	// todo
}

template <class V>
clsArrayPrimBuffer<V>* cls2dArrayPrim<V>::GetBuffer(int index)
{

}

#endif