/* -*- mode: c++ -*- */
#ifndef odaSeqIntObj_h
#define odaSeqIntObj_h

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
class odaSeqIntObj : public omuSeqIntObj
{
public:
    odaSeqIntObj(const odaShortcut& sc, const cppObjList&);
    odaSeqIntObj(const odaSeqIntObj& copy);
    ~odaSeqIntObj();

    // used for dynamic typing.
    static const char* TypeName();

    //
    // (sequence) Interface
    //
    int Length() const;

    omuPrimitive* Index(const int& index) const;

    omuPrimitive* Slice(const int& lo, const int& hi) const;

    omuPrimitive* Repeat(const int& num)const;

    omuPrimitive* Concat(omuSeqIntObj* newSeq)const;

    int Remove(const int& index);

    int RemoveSlice(const int& lo, const int& hi);

//  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    const omuShortcut& BaseShortcut() const { return shortcut; }

private:
    cppObjList  _list; // 624, 78
    odaShortcut shortcut; // 688, 86
};


#define ODASEQINTOBJ_DECL(PYOBJ,CPPOBJ,CPPOBJLIST,NAME)\
typedef odaSeqIntObj<PYOBJ, CPPOBJ, CPPOBJLIST> NAME;

#define ODASEQINTOBJ_IMPL(PYOBJ,CPPOBJ,CPPOBJLIST)\
template class odaSeqIntObj<PYOBJ, CPPOBJ, CPPOBJLIST>;

#endif  // #ifdef odaSeqIntObj_h