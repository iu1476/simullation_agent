#ifndef dbmPtrAdo_T
#define dbmPtrAdo_T

#include <dbmPtrAdo.h>
#include <cowCountedHld.T>
#include <cowIntrusiveCountedHld.T>
#include <clsProxy.T>

#include <clsReadVisitor.h>
#include <clsWriteVisitor.h>
#include <clsClassRegistrar.h>
#include <clsTypeAdapter.h>

template <class T>
dbmPtrAdo<T>::dbmPtrAdo()
{

}

template <class T>
dbmPtrAdo<T>::~dbmPtrAdo()
{

}

template <class T>
dbmPtrAdo<T>::dbmPtrAdo(T* adopt_me)
	: proxy_(adopt_me)
{

}
template <class T>
void dbmPtrAdo<T>::operator=(T* adopt_me)
{
	proxy_.Get() = adopt_me;
}


template <class T>
dbmPtrAdo<T>::dbmPtrAdo(const clsReadVisitor& rv)
	:	proxy_(CLS_READ_PROXY(rv, T, proxy_)),
		m_ClsUid(rv.GetUid())
{

}

template <class T>
void dbmPtrAdo<T>::DBWrite(const clsWriteVisitor& wv) const
{
	CLS_WRITE_CHECK(wv);
	CLS_WRITE_PROXY(wv, proxy_);
}

template <class T>
void dbmPtrAdo<T>::InitializeMetadata(clsClassRegistrar& reg)
{
	reg.CreateClassMD(dbmPtrAdo<T>::DBClassName(), dbmPtrAdo<T>::TypeId(), 800, dbmPtrAdo<T>::Ctor, typNONE)
		.AddDtor(CowDtor)
		.CLS_ATTR_PROXY(proxy_, T);
}

template <class T>
void* dbmPtrAdo<T>::Ctor(clsReadVisitor& rv)
{
	return new dbmPtrAdo<T>(rv);
}

template <class T>
void dbmPtrAdo<T>::CowDtor(clsIntCOW* cow)
{
	if (cow)
		delete reinterpret_cast<cowCountedHld< dbmPtrAdo<T> >*>(cow);
}
#endif