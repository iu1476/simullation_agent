// -*- Mode: C++ -*-
#ifndef clsxcBtree_h
#define clsxcBtree_h

// Begin local includes
//#include <QString>
#include <cowBtree.h>


#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class KEY, class CTYPE, class TYPE>
class clsxcBtree : public cowBtree<KEY, CTYPE>
{
public:
	inline clsxcBtree() : m_ClsUid(clsUid::AllocateUid()) {};

	clsxcBtree<KEY, CTYPE, TYPE>& operator=(const cowBtree<KEY, CTYPE>& rhs);

	clsxcBtree(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;
private:
	clsUid m_ClsUid;
};

template <class KEY, class CTYPE, class TYPE>
clsxcBtree<KEY, CTYPE, TYPE> clsxcBtreeFromCow(const cowBtree<KEY, CTYPE>& cow, TYPE*);

#define CLSxcBTREE_DECL(K,C,T,N)\
typedef clsxcBtree<K,C,T> N;\
COWBTREE_DECL(K,C,N ## COWBTREE);

#define CLSxcBTREE_DECL_ADD(K,C,T,N)\
typedef clsxcBtree<K,C,T> N;

#define CLSxcBTREE_IMPL(K,C,T,N)\
template class clsxcBtree<K,C,T>;\
template clsxcBtree<K,C,T> clsxcBtreeFromCow(const cowBtree<K,C>& cow, T*);\
COWBTREE_IMPL(K,C,N ## COWBTREE);

#define CLSxcBTREE_IMPL_ADD(K,C,T,N)\
template class clsxcBtree<K,C,T>;

#define CLS_ATTR_xcBtree(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT) 
#define CLS_ATTR_xcBtree_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)

#define CLS_ATTR_xcBtreeInt2Obj(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT) 
#define CLS_ATTR_xcBtreeInt2Obj_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapInt2ObjT)
#endif
