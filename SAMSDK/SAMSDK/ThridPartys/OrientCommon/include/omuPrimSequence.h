/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
#ifndef omuPrimSequence_h
#define omuPrimSequence_h

//
// Begin Local Includes
//
#include <climits>
#include <omuPrimitive.h>

//
// End Local Includes
//

//
// Forward Declarations
//
class omuPrimSequence : public omuPrimitive
{
  public:
    virtual ~omuPrimSequence() {}

    //
    // Primitive interface
    //
    
    virtual QString TypeString() const;

    //
    // Sequence Interface
    // a subset of the Python sequence interface
    //

    // Get the length of the sequence
    virtual int Length() const = 0 ;	

    // get a value from the sequence at given index
    virtual const omuPrimitive* Index(int _index) const = 0 ;

    // create new sequence with range of values from original sequence
    virtual omuPrimSequence* Slice(int _lo = 0, int _hi = INT_MAX) const = 0 ;

    // create new sequence which is original sequence repeated n times
    virtual omuPrimSequence* Repeat(int _num) const = 0 ; 

    // create new sequence which is original sequence "+" new sequence
    virtual omuPrimSequence* Concat(omuPrimSequence* _newSeq) const = 0 ;

    const omuPrimitive& operator[](int i) const { return *Index(i); }

    // Are these two needed if this is
    // only for objects imported from Python ?

    // remove value from seq at given index
    // virtual int 
    // Remove(const int32& _index ) = 0 ;  

    // remove range of values from seq 
    // virtual int
    // RemoveSlice(const int32&_lo,  const int32&_hi) = 0 ;

    virtual typTypeTag DynTypeId() const;
    static typTypeTag TypeId();
protected:

    omuPrimSequence(char _type)
	: omuPrimitive(_type) {}

public:

    // Messaging/Database interface
    omuPrimSequence(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
};


// Do not instantiate for abstract class 'omuPrimSequence'


#endif  // #ifdef omuPrimSequence_h
