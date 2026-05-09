/* -*- mode: c++ -*- */
#ifndef PythonHKSifp_KeywordSeqIntObj_h
#define PythonHKSifp_KeywordSeqIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: PythonSAMifpKeywordSequenceIntObj
//
// Description: Python interface to a sequence of keywords
//

// Begin local includes

#include <omuSeqIntObj.h>
#include <inpKeyword.h>

// 

class PythonSAMifpKeywordSequenceIntObj : public omuSeqIntObj
{
public:

    PythonSAMifpKeywordSequenceIntObj(inpKeywordList);
    virtual omuPrimitive* Copy() const;

    virtual int Length() const;
    virtual omuPrimitive* Index(const int&) const;
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index);
    virtual int RemoveSlice(const int& _lo, const int& _hi);

    static const char* TypeName();

private:

    inpKeywordList _keywords;
};

#endif  // #ifdef PythonHKSifp_KeywordSeqIntObj_h