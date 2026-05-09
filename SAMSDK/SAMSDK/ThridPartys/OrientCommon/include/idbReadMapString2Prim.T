#ifndef idbReadMapString2Prim_T
#define idbReadMapString2Prim_T

#include <idbReadMapString2Prim.h>
#include <bioIfilter.h>

template <class T, class A, class I>
idbReadMapString2Prim<T, A, I>::idbReadMapString2Prim(bioIfilter& ifi)
	: ifilt(ifi), iter(0), m_size(0), m_Data(0), first(true)
{
	ifilt >> m_size;
	ifilt >> m_size;

	uint len;
	char* key;
	for (int i = 0; i < m_size; ++i)
	{
		len = 0;
		key = 0;

		ifilt >> len;

		if (len)
		{
			ifilt >> key;
			m_Key = key;
		}
		else
		{
			m_Key.clear();
		}

		if (key)
			free(key);

		ifilt >> m_Data;

		m_Array.Insert(m_Key, m_Data);
	}

	iter = new I(m_Array);
}
template <class T, class A, class I>
idbReadMapString2Prim<T, A, I>::~idbReadMapString2Prim()
{
	if (iter)
		delete iter;
}

template <class T, class A, class I>
int idbReadMapString2Prim<T, A, I>::Size(void)
{
	return m_size;
}

template <class T, class A, class I>
int idbReadMapString2Prim<T, A, I>::Next(void)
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
T idbReadMapString2Prim<T, A, I>::Read(void)
{
	if (iter)
		return iter->CurrentValue();
	else
		return m_Data;
}

template <class T, class A, class I>
QString idbReadMapString2Prim<T, A, I>::ReadKey(void)
{
	if (iter)
		return iter->CurrentKey();
	else
		return m_Key;
}

#endif
