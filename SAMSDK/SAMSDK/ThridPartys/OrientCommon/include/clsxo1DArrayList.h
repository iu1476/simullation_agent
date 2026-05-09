#ifndef clsxo1DArrayList_h
#define clsxo1DArrayList_h

// Begin local includes

#include <cowList.h>

#include <clsTypeTable.h>
#include <clsUid.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class TYPE>
class clsxo1DArrayList : public cowList<TYPE>
{
public:
    inline clsxo1DArrayList()
        : m_ExternalUid(NULL) {};
    inline clsxo1DArrayList(unsigned int sz)
        : cowList<TYPE>(cowEstimateLength, sz), m_ExternalUid(NULL) {};
    inline clsxo1DArrayList(const TYPE* C_arr,
        int C_arrLen,
        int maxSize = 0)
        : cowList<TYPE>(C_arr, C_arrLen, maxSize), m_ExternalUid(NULL) {};
    inline clsxo1DArrayList(const cowList<TYPE>& src)
        : cowList<TYPE>(src), m_ExternalUid(NULL) {};

    // These constructors should be used when writing temporary objects, that have
    // their UIDs stored in the owner class.
    clsxo1DArrayList(const clsUid& uid)
        : m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxo1DArrayList(const clsUid& uid, unsigned int sz)
        : cowList<TYPE>(cowEstimateLength, sz), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxo1DArrayList(const clsUid& uid,
        const TYPE* C_arr,
        int C_arrLen,
        int maxSize = 0)
        : cowList<TYPE>(C_arr, C_arrLen, maxSize), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};
    clsxo1DArrayList(const clsUid& uid, const cowList<TYPE>& src)
        : cowList<TYPE>(src), m_ClsUid(uid), m_ExternalUid(const_cast<clsUid*>(&uid)) {};

    ~clsxo1DArrayList() {
        if (m_ExternalUid) *m_ExternalUid = m_ClsUid;
    }

    clsxo1DArrayList(const clsReadVisitor& rv, clsUid* externalUid = NULL);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
    clsUid* m_ExternalUid;
};

#define CLSxo1DARRAYLIST_DECL(T,N)\
typedef clsxo1DArrayList<T> N;\
COWLIST_DECL(T,N ## BB);

#define CLSxo1DARRAYLIST_DECL_ADD(T,N)\
typedef clsxo1DArrayList<T> N;

#define CLSxo1DARRAYLIST_IMPL(T,N)\
template class clsxo1DArrayList<T>;\
COWLIST_IMPL(T,N ## BB);

#define CLSxo1DARRAYLIST_IMPL_ADD(T,N)\
template class clsxo1DArrayList<T>;

#define CLS_ATTR_xo1DArrayList(MEMBER) AddAttribute(#MEMBER,cls_ObjectT,TYP_TIX_clsList,cls_ColListObjT) 
#define CLS_ATTR_xo1DArrayList_I(MEMBER) AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER),cls_ObjectT,TYP_TIX_clsList,cls_ColListObjT)

#endif
