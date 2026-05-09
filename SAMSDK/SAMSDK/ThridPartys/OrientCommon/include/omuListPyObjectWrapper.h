/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_ListPyObjectWrapper.h
// 
// Description:
//   A List object that is supposed to support the same interface as the
//   python List object.
//     
//

#ifndef omuListPyObjectWrapper_h
#define omuListPyObjectWrapper_h

//
// Begin Local Includes
//
#include <omuPrimList.h>

//
// Class definition
//
class omuListPyObjectWrapper : public omuPrimList
{
public:
    // Constructors, Destructor

    omuListPyObjectWrapper(int size);
    omuListPyObjectWrapper(int size,int max_size);//used when processing part of a list
    ~omuListPyObjectWrapper();

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor *);
    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;
    virtual QString TypeString() const;
};

#endif  // #ifdef omu_ListPyObjectWrapper_h
