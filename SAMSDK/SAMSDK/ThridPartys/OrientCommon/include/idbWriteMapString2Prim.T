#ifndef idbWriteMapString2Prim_T
#define idbWriteMapString2Prim_T

#include <idbWriteMapString2Prim.h>
#include <bioOfilter.h>

template <class T, class A, class I>
idbWriteMapString2Prim<T, A, I>::idbWriteMapString2Prim(bioOfilter& o)
	: clsWriteMapString2Prim<T>(), ofilt(o)
{

}

template <class T, class A, class I>
idbWriteMapString2Prim<T, A, I>::~idbWriteMapString2Prim()
{
	ofilt << m_Array.Size();
	ofilt << m_Array.Size();

	I iter(m_Array);
	iter.First();
	while (!iter.IsDone())
	{
		const QString& key = iter.CurrentKey();
		QByteArray arr = key.toUtf8();
		ofilt << arr.size();
		if (arr.size())
			ofilt << arr.constData();
		ofilt << iter.CurrentValue();

		iter.Next();
	}

}


template <class T, class A, class I>
void idbWriteMapString2Prim<T, A, I>::Write(const QString& key, const T& data)
{
	m_Array.Insert(key, data);
}

template <class T, class A, class I>
bool idbWriteMapString2Prim<T, A, I>::NeedsDeletion() const
{
	return false;
}

#endif
