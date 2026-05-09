#ifndef idbReadListPrim_T
#define idbReadListPrim_T

#include <bioIfilter.h>
#include <idbReadListPrim.h>

template <class T, class A>
idbReadListPrim<T, A>::idbReadListPrim(bioIfilter& ifilter)
	: m_Columns(1), m_index(-1), ifilt(ifilter)
{
	ifilt >> m_size;
	ifilt >> m_Columns;
	int pos = 0;

	while (pos < m_size)
	{
		ifilt >> m_Data;
		m_Array.Append(m_Data);
		++pos;
	}
}

template <class T, class A>
idbReadListPrim<T, A>::~idbReadListPrim()
{
	m_Array.Clear();
}

template <class T, class A>
int idbReadListPrim<T, A>::Size(void)
{
	return m_size;
}

template <class T, class A>
int idbReadListPrim<T, A>::Columns(void)
{
	return m_Columns;
}

template <class T, class A>
int idbReadListPrim<T, A>::Next(void)
{
	return ++m_index < m_size;
}

template <class T, class A>
T idbReadListPrim<T, A>::Read(void)
{
	m_Data = m_Array.ConstGet(m_index);
	return m_Data;
}

template <class T, class A>
int idbReadListPrim<T, A>::Read(T* data, int size)
{
	if (m_index + size >= m_size)
		return 0;

	int pos = 0;
	while (pos < size)
	{
		m_Data = m_Array.ConstGet(m_index + pos);
		data[pos] = m_Data;
		++pos;
	}

	m_index += size;
	return 1;
}
#endif
