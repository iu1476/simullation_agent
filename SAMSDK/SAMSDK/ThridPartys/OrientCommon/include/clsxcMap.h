#ifndef clsxcMap_h
#define clsxcMap_h

// Begin local includes

#include <QString>
#include <cowMap.h>


#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

class clsReadVisitor;
class clsWriteVisitor;

// End local includes

template <class KEY, class CTYPE, class TYPE>
class clsxcMap : public cowMap<KEY, CTYPE>
{
public:
	inline clsxcMap() : m_ClsUid(clsUid::AllocateUid()) {};
	clsxcMap(const clsReadVisitor& rv);
	void DBWrite(const clsWriteVisitor& wv) const;

private:
	clsUid m_ClsUid;
};

#define CLSxcMAP_DECL(K,C,T,N)\
typedef clsxcMap<K,C,T> N;\
COWMAP_DECL(K,C,N ## COWMAP);

#define CLSxcMAP_DECL_ADD(K,C,T,N)\
typedef clsxcMap<K,C,T> N;

#define CLSxcMAP_ITER_DECL_ADD(K,C,T,N)\
CLSxcMAP_DECL_ADD(K,C,T,N);

#define CLSxcMAP_ITER_DECL(K,C,T,N)\
CLSxcMAP_DECL(K,C,T,N);\
typedef cowConstMapIterator<K,C> N ## IT;

#define CLSxcMAP_IMPL(K,C,T,N)\
template class clsxcMap<K,C,T>;\
COWMAP_IMPL(K,C,N ## COWMAP);

#define CLSxcMAP_IMPL_ADD(K,C,T,N)\
template class clsxcMap<K,C,T>;


#define CLSxcMAP_ITER_IMPL(K,C,T,N)\
CLSxcMAP_IMPL(K,C,T,N);\
template class cowConstMapIterator<K,C>;

#define CLSxcMAP_ITER_IMPL_ADD(K,C,T,N)\
CLSxcMAP_IMPL_ADD(K,C,T,N);

#define CLS_ATTR_xcMap(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT) 
#define CLS_ATTR_xcMap_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsMap,cls_ColMapString2ObjT)

#endif