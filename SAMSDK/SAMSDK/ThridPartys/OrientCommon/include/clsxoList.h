#ifndef clsxoList_h
#define clsxoList_h

// Begin local includes

#include <cowList.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class T>
class clsxoList : public cowList<T>
{
public:
	inline clsxoList() : m_ClsUid(clsUid::AllocateUid()) {};
	inline clsxoList(const T& item) : cowList<T>(item), m_ClsUid(clsUid::AllocateUid()) {};

	clsxoList<T>& operator=(const cowList<T>& rhs);

	clsxoList(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

	inline void NewUid() { m_ClsUid.NewUid(); };

private:
	clsUid m_ClsUid;
};

template <class T>
inline bool operator==(const clsxoList<T>& a, const clsxoList<T>& b) { return a.IsEqual(b); };

template <class T>
inline bool operator!=(const clsxoList<T>& a, const clsxoList<T>& b) { return !(a.IsEqual(b)); };

template <class T>
clsxoList<T> clsxoListFromCow(const cowList<T>& cow);

#define CLSxoLIST_DECL(T,N)\
typedef clsxoList<T> N;\
COWLIST_DECL(T,N ## BB);

#define CLSxoLIST_DECL_ADD(T,N)\
typedef clsxoList<T> N;\
COWLIST_DECL_ADD(T,N ## BB);

#define CLSxoLIST_ITER_DECL(T,N)\
typedef clsxoList<T> N;\
COWLIST_ITER_DECL(T,N ## XX);\
typedef N ## XXIT N ## IT;

#define CLSxoLIST_IMPL(T,N)\
template class clsxoList<T>;\
template clsxoList<T> clsxoListFromCow(const cowList<T>& cow);\
COWLIST_IMPL(T,N ## BB);

#define CLSxoLIST_IMPL_ADD(T,N)\
template class clsxoList<T>;\
COWLIST_IMPL_ADD(T,N);

#define CLSxoLIST_ITER_IMPL(T,N)\
template class clsxoList<T>;\
template clsxoList<T> clsxoListFromCow(const cowList<T>& cow);\
COWLIST_ITER_IMPL(T,N ## XX)

#define CLS_ATTR_xoList(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)
#define CLS_ATTR_xoList_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)

#endif