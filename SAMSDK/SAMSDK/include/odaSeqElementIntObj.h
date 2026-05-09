/* -*- mode: c++ -*- */
#ifndef odaSeqElementIntObj_h
#define odaSeqElementIntObj_h

// Begin Local Includes
#include <odbSequenceElement.h>
#include <odaShortcut.h>
#include <omuSeqIntObj.h>
// End Local Includes

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;
class odbSequenceElement;

//
// SECTION: Class definition
//

class odaSeqElementIntObj : public omuSeqIntObj
{
public:
    odaSeqElementIntObj(const odaShortcut& sc,
        const odbSequenceElement&);
    odaSeqElementIntObj(const odaSeqElementIntObj& copy);
    ~odaSeqElementIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // (sequence) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Index(const int& index) const;

    omuPrimitive* Slice(const int& lo, const int& hi) const;

    omuPrimitive* Repeat(const int& num)const;

    omuPrimitive* Concat(omuSeqIntObj* newSeq)const;

    int Remove(const int& index);  //remove value from seq at given index
    // not allowed

    int RemoveSlice(const int& lo, const int& hi);

    virtual omuPrimitive* Copy() const;

    const odbSequenceElement& constObject() const { return _listObj; }

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    odbSequenceElement _listObj;
    odaShortcut shortcut;
};

#endif  // #ifdef odaSeqElementIntObj_h