#ifndef idbWriteMapInt2Prim_T
#define idbWriteMapInt2Prim_T

#include <idbWriteMapInt2Prim.h>

#include <bioOfilter.h>

template <class T, class A, class I>
idbWriteMapInt2Prim<T, A, I>::idbWriteMapInt2Prim(bioOfilter& o)
	:	clsWriteMapInt2Prim<T>(), 
		ofilt(o)
{

}

template <class T, class A, class I>
idbWriteMapInt2Prim<T, A, I>::~idbWriteMapInt2Prim()
{
	ofilt << m_Array.Size();
	ofilt << m_Array.Size();

	I iter(m_Array);
	iter.First();
	while (!iter.IsDone())
	{
		ofilt << iter.CurrentKey();
		ofilt << iter.CurrentValue();
		iter.Next();
	}
}


template <class T, class A, class I>
void idbWriteMapInt2Prim<T, A, I>::Write(const int& key, const T& data)
{
	m_Array.Insert(key, data);
}

template <class T, class A, class I>
bool idbWriteMapInt2Prim<T, A, I>::NeedsDeletion() const
{
	return false;
}

#endif