#ifndef rfmArray_T
#define rfmArray_T

#include <rfmArrayRepr.h>
#include <rfmArray.h>

#include <nexTextException.h>

template <class T, rfmType C>
rfmHandle rfmArray<T, C>::Handle() const
{
	return m_Repr.ConstGet().Handle();
}

template <class T, rfmType C>
int rfmArray<T, C>::Length() const
{
	return m_Repr.ConstGet().Length();
}

template <class T, rfmType C>
int rfmArray<T, C>::Location() const
{
	return m_Repr.ConstGet().Location();
}

template <class T, rfmType C>
void rfmArray<T, C>::Seek(int rowIndex)
{
	m_Repr.GetPtr()->Seek(rowIndex);

}
template <class T, rfmType C>
void rfmArray<T, C>::Truncate(int length)
{
	m_Repr.GetPtr()->Truncate(length);
}

template <class T, rfmType C>
int rfmArray<T, C>::Flush()
{
	return m_Repr.GetPtr()->Flush();
}

template <class T, rfmType C>
int rfmArray<T, C>::Snap()
{
	return m_Repr.GetPtr()->Snap();

}

template <class T, rfmType C>
int rfmArray<T, C>::FieldCount() const
{
	return m_Repr.ConstGet().FieldCount();
}

template <class T, rfmType C>
rfmType rfmArray<T, C>::Type() const
{
	return m_Repr.ConstGet().Type();
}

template <class T, rfmType C>
int rfmArray<T, C>::RowSize() const
{
	return m_Repr.ConstGet().RowSize();

}

template <class T, rfmType C>
cowListString rfmArray<T, C>::GetObjStatistics() const
{
	return m_Repr.ConstGet().GetObjStatistics();
}

template <class T, rfmType C>
size_t rfmArray<T, C>::SpaceLength() const
{
	return m_Repr.ConstGet().SpaceLength();

}

template <class T, rfmType C>
size_t rfmArray<T, C>::SpaceAllocation() const
{
	return m_Repr.ConstGet().SpaceAllocation();
}

template <class T, rfmType C>
int rfmArray<T, C>::CopyAllowed(const rfmArray<T, C>& source) const
{
	return m_Repr.ConstGet().CopyAllowed(source.m_Repr.ConstGet());
}

template <class T, rfmType C>
void rfmArray<T, C>::Append(rfmArray<T, C>& source)
{
	return m_Repr.GetPtr()->Append(*source.m_Repr.GetPtr());

}

template <class T, rfmType C>
int rfmArray<T, C>::Write(const T* data, int rowCount)
{
	if (!data)
		SAM_THROW(nexTextException("data != NULL"));

	if (rowCount <= 0)
        SAM_THROW(nexTextException("rowCount > 0"));

	m_Repr.GetPtr()->WriteArray(data, rowCount * m_Repr.ConstGet().FieldCount());

	return rowCount;
}

template <class T, rfmType C>
int rfmArray<T, C>::Read(T* data, int rowCount)
{
	if (!data)
        SAM_THROW(nexTextException("data != NULL"));

	if (rowCount <= 0)
        SAM_THROW(nexTextException("rowCount > 0"));

	return m_Repr.GetPtr()->ReadArray(data, rowCount * m_Repr.ConstGet().FieldCount());
}

#endif