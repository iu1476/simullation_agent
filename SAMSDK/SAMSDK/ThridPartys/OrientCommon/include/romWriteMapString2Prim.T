#include <romWriteMapString2Prim.h>
#include <romTransporter.h>

template <class T, class A>
romWriteMapString2Prim<T, A>::romWriteMapString2Prim(romTransporter& transporter)
	:	clsWriteMapString2Prim<T>(),
		m_Array(transporter.Database())
{

}

template <class T, class A>
romWriteMapString2Prim<T, A>::romWriteMapString2Prim(romTransporter& transporter, rfmHandle handle)
	:	clsWriteMapString2Prim<T>(),
		m_Array(transporter.Database(), handle)
{
	m_Array.Truncate(0);
}

template <class T, class A>
romWriteMapString2Prim<T, A>::~romWriteMapString2Prim()
{

}

template <class T, class A>
void romWriteMapString2Prim<T, A>::Write(const QString& key, const T& data)
{
	m_Array.Write(key, data);
}