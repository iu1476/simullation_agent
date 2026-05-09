#ifndef clsxc1DArrayList_h
#define clsxc1DArrayList_h

// Begin local includes

#include <typTypeTag.h>
#include <cowList.h>
#include <clsUid.h>
#include <clsTypeTable.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class CTYPE, class TYPE>
class clsxc1DArrayList : public cowList<CTYPE>
{
public:
    inline clsxc1DArrayList()
        : cowList<CTYPE>(), m_ClsUid(clsUid::AllocateUid()) {};
    inline clsxc1DArrayList(unsigned int sz)
        : cowList<CTYPE>(cowEstimateLength, sz), m_ClsUid(clsUid::AllocateUid()) {};
    inline clsxc1DArrayList(const CTYPE* C_arr,
        int C_arrLen,
        int maxSize = 0)
        : cowList<CTYPE>(C_arr, C_arrLen, maxSize), m_ClsUid(clsUid::AllocateUid()) {};
    inline clsxc1DArrayList(const cowList<CTYPE>& src)
        : cowList<CTYPE>(src), m_ClsUid(clsUid::AllocateUid()) {};

    clsxc1DArrayList(const clsReadVisitor& rv);

    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};

#define CLSxc1DARRAYLIST_DECL(C,T,N)\
typedef clsxc1DArrayList<C,T> N;\
COWLIST_DECL(C,N ## BB)

#define CLSxc1DARRAYLIST_DECL_ADD(C,T,N)\
typedef clsxc1DArrayList<C,T> N;

#define CLSxc1DARRAYLIST_IMPL(C,T,N)\
template class clsxc1DArrayList<C,T>;\
COWLIST_IMPL(C,N ## BB)

#define CLSxc1DARRAYLIST_IMPL_ADD(C,T,N)\
template class clsxc1DArrayList<C,T>;

#define CLS_ATTR_xc1DArrayList(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsList,cls_ColListObjT) 
#define CLS_ATTR_xc1DArrayList_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsList,cls_ColListObjT)

#endif
