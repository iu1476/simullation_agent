/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: omu_PrimList.h
// 
// Description:
//   A List object that is supposed to support the same interface as the
//   python List object.
//     
//

#ifndef omuPrimList_h
#define omuPrimList_h

//
// Begin Local Includes
//

#include <omuPrimTuple.h>

//
// Class definition
//
class omuPrimList : public omuPrimTuple
{
  public:
    // Constructors, Destructor

    omuPrimList(int size,char type='(');
    omuPrimList(int size,int max_size,char type='(');//used when processing part of a list


    // Construct from cow lists
    omuPrimList(const cowListInt& list, char type = '(')
        : omuPrimTuple(list, type), maxSize(list.Length()) {}
    omuPrimList(const cowListFloat& list,char type='(')
	: omuPrimTuple(list,type),maxSize(list.Length()) {}
    omuPrimList(const cowListString&list,char type='(')
	: omuPrimTuple(list,type),maxSize(list.Length()) {}
    omuPrimList(const cowListEnum& list, char type = '(')
        : omuPrimTuple(list, type), maxSize(list.Length()) {}

    virtual ~omuPrimList();

    //
    // Visitor Accept method
    //
    virtual void Accept(omuPrimVisitor *);
    //  nedded to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const ;
    virtual QString TypeString() const;

    // Create an orphan List  by slicing the tuple from
    // i to j.
    omuPrimSequence *Slice(int i, int j) const; // orphan return.
    omuPrimSequence *Repeat(int _num) const; 
    omuPrimSequence *Concat(omuPrimSequence *_newSeq) const;

    int MaxSize() const { return maxSize; }

  protected:

    int maxSize;

public:
};



#endif  // #ifdef omu_PrimList_h
