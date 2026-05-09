/* -*- mode: c++ -*- */
#ifndef clsxoMap_h
#define clsxoMap_h

// Begin local includes

#include <cowMap.h>
#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes
class clsReadVisitor;
class clsWriteVisitor;

template <class KEY, class TYPE>
class clsxoMap : public cowMap<KEY, TYPE>
{
public:
	inline clsxoMap() : m_ClsUid(clsUid::AllocateUid()) {};

	clsxoMap(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

#define CLSxoMAP_DECL(K,T,N)\
typedef clsxoMap<K,T> N;\
COWMAP_DECL(K,T,N ## COWMAP);

#define CLSxoMAP_DECL_ADD(K,T,N)\
typedef clsxoMap<K,T> N;

#define CLSxoMAP_ITER_DECL_ADD(K,T,N)\
CLSxoMAP_DECL_ADD(K,T,N);

#define CLSxoMAP_ITER_DECL(K,T,N)\
CLSxoMAP_DECL(K,T,N);\
typedef cowConstMapIterator<K,T> N ## IT;

#define CLSxoMAP_IMPL(K,T,N)\
template class clsxoMap<K,T>;\
COWMAP_IMPL(K,T,N ## COWMAP);

#define CLSxoMAP_IMPL_ADD(K,T,N)\
template class clsxoMap<K,T>;

#define CLSxoMAP_ITER_IMPL(K,T,N)\
CLSxoMAP_IMPL(K,T,N);\
template class cowConstMapIterator<K,T>;

#define CLSxoMAP_ITER_IMPL_ADD(K,T,N)\
CLSxoMAP_IMPL_ADD(K,T,N);

#define CLS_ATTR_xoMap(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ObjT) 
#define CLS_ATTR_xoMap_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapString2ObjT)

#define CLS_ATTR_xoMapInt2Obj(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT) 
#define CLS_ATTR_xoMapInt2Obj_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT)

#endif
