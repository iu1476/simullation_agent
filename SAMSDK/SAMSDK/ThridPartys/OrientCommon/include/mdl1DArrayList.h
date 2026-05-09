/* -*- mode: c++ -*- */
#ifndef mdl1DArrayList_h
#define mdl1DArrayList_h
///////////////////////////////////////////////////////////////////////////////
//
// Name: mdl1DArrayList.h
//
// Description:  This is an array of cows that is persistent on the database.
// 

// Begin local includes
#include <clsxc1DArrayList.h>
#include <cowArrayCOW.h>
#include <clsUid.h>

// Forward declarations
class clsReadVisitor;
class clsWriteVisitor;
class clsClassRegistrar;

// For instantiation help, see the macros at the end of this file

// Class definition

template <class C, class T>
class mdl1DArrayList: public clsxc1DArrayList<C,T>
{
public:

    mdl1DArrayList() {}
    mdl1DArrayList(const clsxc1DArrayList<C,T>& l):
	clsxc1DArrayList<C,T>(l) {}
    mdl1DArrayList(const cowList<C>& l):
	clsxc1DArrayList<C,T>(l) {}
    mdl1DArrayList(int sz): clsxc1DArrayList<C,T>(sz) {}

    // Interface consistent with cowList
    int Size() const { 
	return clsxc1DArrayList<C,T>::Length(); 
    }
    bool IsEmpty() const {
	return clsxc1DArrayList<C,T>::IsEmpty();
    }
    void Append(const T& item) { 
	clsxc1DArrayList<C,T>::Append(item); 
    }
    void Append(const mdl1DArrayList<C,T>& l) { 
	clsxc1DArrayList<C,T>::Concatenate(l);
    }
    T& Get(int i) { 
	return clsxc1DArrayList<C,T>::Get(i).Get(); 
    }
    const T& ConstGet(int i) const { 
	return clsxc1DArrayList<C,T>::ConstGet(i).ConstGet();
    }
    const T& operator[](int i) const { return ConstGet(i); }

    mdl1DArrayList<C,T> Slice(int start, int last) const {
	return static_cast<cowList<C> >(clsxc1DArrayList<C,T>::Slice(start, last));
    }
    bool Remove(int i) { 
	clsxc1DArrayList<C,T>::RemoveIndex(i);
	return true;
    }
    void ClearAll() { 
	clsxc1DArrayList<C,T>::Clear(); 
    }
    
    // Messaging/database interface
    mdl1DArrayList(const clsReadVisitor& rv):
	clsxc1DArrayList<C,T>(rv) {}
    virtual void DBWrite(const clsWriteVisitor& wv) const {
	clsxc1DArrayList<C,T>::DBWrite(wv);
    }
};


///////////
//
// Public Instantiation macros.
//

#define MDL1DARRAYLIST_DECL(TYPE,NAME) \
CLS_xc1DARRAYLIST_DECL(TYPE ## COW, TYPE, NAME ## IMPL); \
typedef mdl1DArrayList<TYPE ## COW, TYPE> NAME;

#define MDL1DARRAYLIST_DECL_ADD(TYPE,NAME) \
typedef mdl1DArrayList<TYPE ## COW, TYPE> NAME;

//
// This macro goes in the .C file.
//
// Remember to include mdl1DArrayList.T!
//
#define MDL1DARRAYLIST_IMPL(TYPE,NAME)          \
CLSxc1DARRAYLIST_IMPL(TYPE ## COW, TYPE, NAME ## IMPL); \
template class mdl1DArrayList<TYPE ## COW, TYPE>;

#define MDL1DARRAYLIST_IMPL_ADD(TYPE,NAME)          \
template class mdl1DArrayList<TYPE ## COW, TYPE>;

#endif  // #ifdef mdl1DArrayList_h
