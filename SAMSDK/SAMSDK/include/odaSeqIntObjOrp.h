/* -*- mode: c++ -*- */
#ifndef odaSeqIntObjOrp_h
#define odaSeqIntObjOrp_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//

#include <omuSeqIntObj.h>
#include <odaShortcut.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuArguments;

//
// SECTION: Class definition
//

template <class pyObj, class cppObj, class cppObjList>
class odaSeqIntObjOrp : public omuSeqIntObj
{
public:
    odaSeqIntObjOrp(const odaShortcut& sc, const cppObjList&);
    odaSeqIntObjOrp(const odaSeqIntObjOrp& copy);
    ~odaSeqIntObjOrp();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // (sequence) Interface
    //
    int Length() const;		// Get the length of the map

    omuPrimitive* Index(const int& index) const;

    omuPrimitive* Slice(const int& lo, const int& hi) const;  //original sequence

    omuPrimitive* Repeat(const int& num)const;

    omuPrimitive* Concat(omuSeqIntObj* newSeq)const;

    int Remove(const int& index);
    int RemoveSlice(const int& lo, const int& hi);
    virtual omuPrimitive* Copy() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    cppObjList  List;
    odaShortcut shortcut;
};

#define ODASEQINTOBJORP_DECL(PYOBJ,CPPOBJ,CPPOBJLIST,NAME)\
typedef  odaSeqIntObjOrp<PYOBJ,CPPOBJ,CPPOBJLIST> NAME;

#define ODASEQINTOBJORP_IMPL(PYOBJ,CPPOBJ,CPPOBJLIST)\
template class odaSeqIntObjOrp<PYOBJ,CPPOBJ,CPPOBJLIST>;

#endif  // #ifdef odaSeqIntObjOrp_h