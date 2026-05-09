/* -*- mode: c++ -*- */
#ifndef odaSeqNodeIntObj_h
#define odaSeqNodeIntObj_h

// Begin Local Includes
#include <omuSeqIntObj.h>
#include <odbSequenceNode.h>
#include <odaShortcut.h>

// End Local Includes

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class odbSequenceNode;

//
// SECTION: Class definition
//

class odaSeqNodeIntObj : public omuSeqIntObj
{
public:
    odaSeqNodeIntObj(
        const odaShortcut& sc,
        const odbSequenceNode& ref
    );
    odaSeqNodeIntObj(const odaSeqNodeIntObj& copy);
    ~odaSeqNodeIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // (sequence) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Index(const int& index) const;

    omuPrimitive* Slice(const int& lo, const int& hi) const;  //original sequence

    omuPrimitive* Repeat(const int& num)const; //repeated n times

    omuPrimitive* Concat(omuSeqIntObj* newSeq)const; // "+" new sequence
    // not allowed

    int Remove(const int& index);

    int RemoveSlice(const int& lo, const int& hi);

    //  needed to support cowList of omu primitive cows
    virtual omuPrimitive* Copy() const;

    const odbSequenceNode& constObject() const { return _listObj; }

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSequenceNode _listObj;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSeqNodeIntObj_h