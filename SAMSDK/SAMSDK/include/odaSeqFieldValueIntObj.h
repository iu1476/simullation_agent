/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: 
// 
// Description:
//    Defines an Interface Object that supports ODB steps
//


#ifndef odaSeqFieldValueIntObj_h
#define odaSeqFieldValueIntObj_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <omuSeqIntObj.h>

#include <odbSequenceFieldValue.h>
#include <odaShortcut.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//

class odaSeqFieldValueIntObj : public omuSeqIntObj
{
public:
    odaSeqFieldValueIntObj(const odaShortcut &sc, const odbSequenceFieldValue&);
    odaSeqFieldValueIntObj(const odaSeqFieldValueIntObj&  copy );
    ~odaSeqFieldValueIntObj();

    // used for dynamic typing.
    static const char *TypeName();

    //
    // (sequence) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive *  //get a value from the sequence at given index
    Index(const int&  index) const;

    omuPrimitive *  //create new sequence with range of values from
    Slice(const int& lo,const int& hi) const;  //original sequence

    omuPrimitive *   //create new sequence which is original sequence
    Repeat(const int& num )const; //repeated n times
				// not allowed

    omuPrimitive *   //create new sequence which is original sequence
    Concat(omuSeqIntObj * newSeq )const ; // "+" new sequence
				// not allowed

    int
    Remove(const int& index );  //remove value from seq at given index
				// not allowed

    int                         //remove range of values from seq
    RemoveSlice(const int& lo,  const int& hi);
				// not allowed

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive  *Copy () const;
    const omuShortcut &BaseShortcut() const { return shortcut;}

private:
    odbSequenceFieldValue  List;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSeqFieldValueIntObj_h
