#ifndef dbmCowAdo_T
#define dbmCowAdo_T

#include <dbmCowAdo.h>

#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>
#include <clsWriteVisitor.h>
#include <clsReadVisitor.h>

template <class T, class COW>
dbmCowAdo<T, COW>::dbmCowAdo()
	: proxy_(), m_ClsUid()
{

}

template <class T, class COW>
dbmCowAdo<T, COW>::~dbmCowAdo()
{

}

template <class T, class COW>
dbmCowAdo<T, COW>::dbmCowAdo(const T& copy_me)
	: proxy_(copy_me)
{

}

// This constructor constructs a COW by *ADOPTING* a value.
template <class T, class COW>
dbmCowAdo<T, COW>::dbmCowAdo(T* adopt_me)
	: proxy_(adopt_me)
{

}

// The ConstGet method returns a const reference to the current value.
template <class T, class COW>
const T& dbmCowAdo<T, COW>::ConstGet() const
{
	return proxy_.ConstGet().ConstGet();
}

// The Get method returns a mutable reference to the current value.
// The reference will be unique among all ADOs and it will
// receive its own identity.
template <class T, class COW>
T& dbmCowAdo<T, COW>::Get()
{
	return proxy_.Get().Get();
}

template <class T, class COW>
dbmCowAdo<T, COW>::dbmCowAdo(const clsReadVisitor& rv)
	:	proxy_(CLS_READ_PROXY(rv, T, proxy_)),
		m_ClsUid(rv.GetUid())
{

}
template <class T, class COW>
void dbmCowAdo<T, COW>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_PROXY(wv, proxy_);
}

template <class T, class COW>
void dbmCowAdo<T, COW>::InitializeMetadata(clsClassRegistrar& reg)
{
	reg.CreateClassMD(dbmCowAdo<T, COW>::DBClassName(), dbmCowAdo<T, COW>::TypeId(), 800, dbmCowAdo<T, COW>::Ctor, typNONE)
		.CLS_ATTR_PROXY(proxy_, T);
}

template <class T, class COW>
void* dbmCowAdo<T, COW>::Ctor(clsReadVisitor& rv)
{
	return new dbmCowAdo<T, COW>(rv);
}

#endif