#ifndef romAgentListPrim_T
#define romAgentListPrim_T

// Begin local includes
#include <romAgentListPrim.h>
#include <romTransporter.h>
#include <rfmDatabase.h>
// End local includes

template <class V, class A>
romAgentListPrim<V, A>::romAgentListPrim(romTransporter& transporter, int oid)
	:	clsAgentListPrim<V>(),
		m_RefCount(0),
		m_Transporter(transporter),
		m_Array(transporter.Database()),
		m_Oid(oid)
{
	m_Array.Flush();
}

template <class V, class A>
romAgentListPrim<V, A>::romAgentListPrim(romTransporter& transporter, int oid, const rfmHandle& handle, int columns)
	: clsAgentListPrim<V>(),
		m_RefCount(0),
		m_Transporter(transporter),
		m_Array(transporter.Database(), handle),
		m_Oid(oid),
		m_Columns(columns)
{

}


template <class V, class A>
romAgentListPrim<V, A>::~romAgentListPrim()
{

}

template <class V, class A>
int romAgentListPrim<V, A>::Size(void) const
{
	return m_Array.Length();
}

template <class V, class A>
int romAgentListPrim<V, A>::Columns(void) const
{
	return m_Columns;
}

template <class V, class A>
int romAgentListPrim<V, A>::Snap(void)
{
	return m_Array.Snap();
}

template <class V, class A>
void romAgentListPrim<V, A>::Flush(void)
{
	m_Array.Flush();
}

template <class V, class A>
void romAgentListPrim<V, A>::Store(int base, int len, const V* data)
{
	m_Array.Seek(base);
	m_Array.Write(data, len);
}

template <class V, class A>
int romAgentListPrim<V, A>::Fetch(int base, int len, V* data)
{
	m_Array.Seek(base);
	return m_Array.Read(data, len);
}

template <class V, class A>
void romAgentListPrim<V, A>::RefCountInc(void)
{
	++m_RefCount;
}

template <class V, class A>
void romAgentListPrim<V, A>::RefCountDec(void)
{
	--m_RefCount;
}

template <class V, class A>
int  romAgentListPrim<V, A>::GetRefCount(void) const
{
	return m_RefCount;
}


template <class V, class A>
int romAgentListPrim<V, A>::ReadOnly(void) const
{
	return m_Transporter.Database().ReadOnly();
}

template <class V, class A>
void romAgentListPrim<V, A>::RegisterPC(clsPC* pc) const
{
	m_Transporter.RegisterPC(pc);
}

#endif