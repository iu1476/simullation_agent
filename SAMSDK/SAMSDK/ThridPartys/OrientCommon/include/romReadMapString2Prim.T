#ifndef romReadMapString2Prim_T
#define romReadMapString2Prim_T

#include <romReadMapString2Prim.h>
#include <romTransporter.h>

template <class T, class A>
romReadMapString2Prim<T, A>::romReadMapString2Prim(romTransporter& transporter, const rfmHandle& handle)
	:	clsReadMapString2Prim<T>(),
		m_Array(transporter.Database(), handle)
{

}

template <class T, class A>
romReadMapString2Prim<T, A>::~romReadMapString2Prim()
{

}



template <class T, class A>
int romReadMapString2Prim<T, A>::Size(void)
{
	return m_Array.Length();
}

template <class T, class A>
int romReadMapString2Prim<T, A>::Next(void)
{
	return m_Array.Read(m_Key, m_Data);
}

template <class T, class A>
T romReadMapString2Prim<T, A>::Read(void)
{
	return m_Data;
}

template <class T, class A>
QString romReadMapString2Prim<T, A>::ReadKey(void)
{
	return m_Key;
}

#endif