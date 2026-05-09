/* -*- mode: c++ -*- */
#ifndef clsxcList_h
#define clsxcList_h

// Begin local includes

#include <cowList.h>
#include <clsTypeTable.h>
#include <clsUid.h>


// End local includes
class clsReadVisitor;
class clsWriteVisitor;

template <class CTYPE, class TYPE>
class clsxcList : public cowList<CTYPE>
{
public:
    inline clsxcList() {}
    inline clsxcList(const CTYPE& item) : cowList<CTYPE>(item) {}
    inline clsxcList(unsigned int sz)
        : cowList<CTYPE>(cowEstimateLength, sz) {};

    clsxcList<CTYPE, TYPE>& operator=(const cowList<CTYPE>& rhs);

    clsxcList(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

    inline void NewUid() { m_ClsUid.NewUid(); }

private:
    clsUid m_ClsUid;
};

template <class CTYPE, class TYPE>
inline bool operator==(const clsxcList<CTYPE, TYPE>& a, const clsxcList<CTYPE, TYPE>& b) { return a.IsEqual(b); };

template <class CTYPE, class TYPE>
inline bool operator!=(const clsxcList<CTYPE, TYPE>& a, const clsxcList<CTYPE, TYPE>& b) { return !(a.IsEqual(b)); };

template <class CTYPE, class TYPE>
clsxcList<CTYPE, TYPE> clsxcListFromCow(const cowList<CTYPE>& cow, TYPE*);

#define CLSxcLIST_DECL(C,T,N)\
typedef clsxcList<C,T> N;\
COWLIST_DECL(C,N ## BB);

#define CLSxcLIST_DECL_ADD(C,T,N)\
typedef clsxcList<C,T> N;\
COWLIST_DECL_ADD(C,N ## BB);

#define CLSxcLIST_ITER_DECL(C,T,N)\
typedef clsxcList<C,T> N;\
COWLIST_ITER_DECL(C,N ## XX);\
typedef N ## XXIT N ## IT;

#define CLSxcLIST_IMPL(C,T,N)\
template class clsxcList<C,T>;\
template clsxcList<C,T> clsxcListFromCow(const cowList<C>& cow, T*);\
COWLIST_IMPL(C,N ## BB);

#define CLSxcLIST_IMPL_ADD(C,T,N)\
template class clsxcList<C,T>;\
COWLIST_IMPL_ADD(C,N);

#define CLSxcLIST_ITER_IMPL(C,T,N)\
template class clsxcList<C,T>;\
template clsxcList<C,T> clsxcListFromCow(const cowList<C>& cow, T*);\
COWLIST_ITER_IMPL(C,N ## XX);

#define CLS_ATTR_xcList(MEMBER) AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)
#define CLS_ATTR_xcList_I(MEMBER) AddAttribute(cls_FieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsList, cls_ColListObjT)

#endif
