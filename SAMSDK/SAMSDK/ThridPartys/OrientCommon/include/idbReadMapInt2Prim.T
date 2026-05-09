#ifndef idbReadMapInt2Prim_T
#define idbReadMapInt2Prim_T

#include <idbReadMapInt2Prim.h>
#include <bioIfilter.h>

template <class T, class A, class I>
idbReadMapInt2Prim<T, A, I>::idbReadMapInt2Prim(bioIfilter& ifi)
	:	ifilt(ifi), 
		iter(0), 
		m_size(0), 
		m_Data(0), 
		first(true)
{
	ifilt >> m_size;
	ifilt >> m_size;

	for (int i = 0; i < m_size; ++i)
	{
		ifilt >> m_Key;
		ifilt >> m_Data;

		m_Array.Insert(m_Key, m_Data);
	}

	iter = new I(m_Array);
}
template <class T, class A, class I>
idbReadMapInt2Prim<T, A, I>::~idbReadMapInt2Prim()
{
	if (iter)
		delete iter;
}

template <class T, class A, class I>
int idbReadMapInt2Prim<T, A, I>::Size(void)
{
	return m_size;
}

template <class T, class A, class I>
int idbReadMapInt2Prim<T, A, I>::Next(void)
{
	if (!iter)
		return 0;

	if (first)
	{
		iter->First();
		first = false;
	}
	else
	{
		iter->Next();
	}

	return !iter->IsDone();
}

template <class T, class A, class I>
T idbReadMapInt2Prim<T, A, I>::Read(void)
{
	if (iter)
		return iter->CurrentValue();
	else
		return m_Data;
}

template <class T, class A, class I>
int idbReadMapInt2Prim<T, A, I>::ReadKey(void)
{
	if (iter)
		return iter->CurrentKey();
	else
		return m_Key;
}

#endif
