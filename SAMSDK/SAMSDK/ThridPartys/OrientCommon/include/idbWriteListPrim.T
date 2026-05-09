#ifndef idbWriteListPrim_T
#define idbWriteListPrim_T

#include <idbWriteListPrim.h>
#include <bioOfilter.h>

template <class T, class A>
idbWriteListPrim<T, A>::idbWriteListPrim(bioOfilter& ofilter, int col)
	: ofilt(ofilter), m_col(col)
{

}

template <class T, class A>
idbWriteListPrim<T, A>::~idbWriteListPrim()
{
	ofilt << m_Array.Length();
	ofilt << m_col;

	for (int i = 0; i < m_Array.Length(); ++i)
		ofilt << m_Array.ConstGet(i);

	m_Array.Clear();
}

template <class T, class A>
void idbWriteListPrim<T, A>::Write(const T& data)
{
	m_Array.Append(data);
}

template <class T, class A>
void idbWriteListPrim<T, A>::Write(const T* data, int size)
{
	for (int i = 0; i < size; ++i)
		m_Array.Append(data[i]);
}

template <class T, class A>
bool idbWriteListPrim<T, A>::NeedsDeletion() const
{
	return false;
}

#endif
