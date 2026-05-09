// -*- Mode: C++ -*-
#ifndef clsxoBtree_h
#define clsxoBtree_h

// Begin local includes

#include <QString>
#include <cowBtree.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes


template <class KEY, class TYPE>
class clsxoBtree : public cowBtree<KEY, TYPE>
{
public:
	inline clsxoBtree() : m_ClsUid(clsUid::AllocateUid()) {};

	clsxoBtree<KEY, TYPE>& operator=(const cowBtree<KEY, TYPE>& rhs);

	clsxoBtree(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

template <class KEY, class TYPE>
clsxoBtree<KEY, TYPE> clsxoBtreeFromCow(const cowBtree<KEY, TYPE>& cow);

#define CLSxoBTREE_DECL(K,T,N)\
typedef clsxoBtree<K,T> N;\
COWBTREE_DECL(K,T,N ## COWBTREE);

#define CLSxoBTREE_DECL_ADD(K,T,N)\
typedef clsxoBtree<K,T> N;

#define CLSxoBTREE_IMPL(K,T,N)\
template class clsxoBtree<K,T>;\
template clsxoBtree<K,T> clsxoBtreeFromCow(const cowBtree<K,T>& cow);\
COWBTREE_IMPL(K,T,N ## COWBTREE);

#define CLSxoBTREE_IMPL_ADD(K,T,N)\
template class clsxoBtree<K,T>;

#define CLS_ATTR_xoBtree(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT) 
#define CLS_ATTR_xoBtree_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)

#define CLS_ATTR_xoBtreeInt2Obj(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT) 
#define CLS_ATTR_xoBtreeInt2Obj_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT)


#endif
