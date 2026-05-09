// -*- Mode: C++ -*-
#ifndef clsxcUintTable_h
#define clsxcUintTable_h

// Begin local includes

#include <omiUintTable.h>

#include <clsUid.h>
#include <clsTypeTable.h>
#include <clsCollectionType.h>
#include <clsFieldHandle.h>

// End local includes

class clsReadVisitor;
class clsWriteVisitor;

template <class T> class cowCountedHld;
template <class T, class Dup> class cowCOW;

// Need this because cow_COWs and cow_CountedHlds do not have default constructors
template <class CTYPE, class TYPE>
class clsxcUintTableCowWrap : public CTYPE
{
public:
    clsxcUintTableCowWrap(TYPE* t = NULL) : CTYPE(t) {}
    clsxcUintTableCowWrap(const CTYPE& ct) : CTYPE(ct) {}
    void operator=(TYPE* t) { CTYPE::operator = (t); }
    void operator=(const CTYPE& ct) { CTYPE::operator = (ct); }
};


template <class CTYPE, class TYPE>
class clsxcUintTable : public omiUintTable< clsxcUintTableCowWrap<CTYPE, TYPE> >
{
public:

    clsxcUintTable() {}

    clsxcUintTable(unsigned int high_bit, unsigned int mid_bit, unsigned int init_pointer_sz)
        : omiUintTable< clsxcUintTableCowWrap<CTYPE, TYPE> >(high_bit, mid_bit, init_pointer_sz)
    {

    }

    bool ConstGetValue(unsigned int key, CTYPE& value) const
    {
        clsxcUintTableCowWrap<CTYPE, TYPE> temp;
        if (omiUintTable<clsxcUintTableCowWrap<CTYPE, TYPE> >::ConstGetValue(key, temp))
        {
            value = temp;
            return true;
        }
        return false;
    }

    bool Remove(unsigned int key)
    {
        if (omiUintTable<clsxcUintTableCowWrap<CTYPE, TYPE> >::IsMember(key))
        {
            clsxcUintTableCowWrap<CTYPE, TYPE>& temp = omiUintTable<clsxcUintTableCowWrap<CTYPE, TYPE> >::Get(key);
            temp = 0;
            omiUintTable<clsxcUintTableCowWrap<CTYPE, TYPE> >::Remove(key);
            return true;
        }
        else
        {
            return false;
        }
    }

private:
    const TYPE& Dereference(const cowCountedHld<TYPE>& hld) const 
    {
        return hld.GetRef();
    }
    
    template <class Dup> const TYPE& Dereference(const cowCOW<TYPE, Dup>& hld) const 
    {
        return hld.ConstGet();
    }

public:
    clsxcUintTable(const clsReadVisitor& rv);
    void DBWrite(const clsWriteVisitor& wv) const;

private:
    clsUid m_ClsUid;
};



#define CLSxcUINTTABLE_DECL(C,T,N)                     \
    typedef clsxcUintTable<C,T> N;                     \
    typedef clsxcUintTableCowWrap<C,T> N ## Ptr;       \
    OMIUINTTABLE_DECL(N ## Ptr,N ## TABLE);            \
    typedef N ## TABLEIT  N ## IT;                      \
    typedef N ## TABLESIT N ## SIT

#define CLSxcUINTTABLE_IMPL(C,T,N)                                     \
    template class clsxcUintTable<C,T>;                                \
    template class clsxcUintTableCowWrap<C,T>;                         \
    template <> void omiBlockedArray<N ## Ptr>:: BlockInitialize(N ## Ptr*) {} \
    template <> void omiBlockedArray<N ## Ptr>:: BlockCopy(N ## Ptr *newPtr, const N ## Ptr *oldPtr) { \
        for (int i = 0; i < blockSize; i++) newPtr[i] = oldPtr[i]; }    \
    OMIUINTTABLE_IMPL(N ## Ptr,N ## TABLE)

#define CLS_ATTR_xcUintTable(MEMBER)\
    AddAttribute(#MEMBER, cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT) 
#define CLS_ATTR_xcUintTable_I(MEMBER)\
    AddAttribute(clsFieldHandle(#MEMBER,e_ ## MEMBER), cls_ObjectT, TYP_TIX_clsMap, cls_ColMapInt2ObjT)

#endif