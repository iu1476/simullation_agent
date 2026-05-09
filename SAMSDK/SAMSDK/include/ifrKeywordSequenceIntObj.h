/* -*- mode: c++ -*- */
#ifndef ifrSequenceKeywordIntObj_h
#define ifrSequenceKeywordIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: ifrKeywordSequenceIntObj
//
// Description: Python interface to a sequence of keywords
//

// Begin local includes

#include <omuSeqIntObj.h>
#include <inpCoord.h>
#include <inpElement.h>
#include <inpKeyword.h>
#include <inpMSetMap.h>
#include <inpMSurfaceMap.h>
#include <inpTransformationMap.h>

// 

class ifrKeywordSequenceIntObj : public omuSeqIntObj
{
public:

    ifrKeywordSequenceIntObj(const omuShortcut&,
        const inpKeywordList& keywords,
        const cowListString& context);
    ifrKeywordSequenceIntObj(const omuShortcut&,
        const inpKeywordList& keywords,
        const inpMSetMap& pnsets,
        const inpMSetMap& pelsets,
        const inpMSetMap& ansets,
        const inpMSetMap& aelsets,
        const inpMSurfaceMap& psurfaces,
        const inpMSurfaceMap& asurfaces,
        const inpCoordMap& pnodeMap,
        const inpCoordMap& anodeMap,
        const inpElementMap& pelemMap,
        const inpElementMap& aelemMap,
        const inpTransformationMap& atransMap,
        const cowListString& context);
    virtual omuPrimitive* Copy() const;
    virtual QString FullRepr() const;

    virtual int Length() const;
    virtual omuPrimitive* Index(const int&) const;
    virtual omuPrimitive* Slice(const int& _lo, const int& _hi) const;
    virtual omuPrimitive* Repeat(const int& _num) const;
    virtual omuPrimitive* Concat(omuSeqIntObj* _newSeq) const;
    virtual int Remove(const int& _index);
    virtual int RemoveSlice(const int& _lo, const int& _hi);

    // Get individual keyword in sequence

    omuPrimitive* GetKeyword(int) const;

    static const char* TypeName();

private:

    omuPrimitive* GetIntObj(const inpKeyword&, int) const;

    inpKeywordList keywords; // 624
    inpMSetMap partNsets; // 656
    inpMSetMap partElsets; // 704
    inpMSetMap assemblyNsets; // 752
    inpMSetMap assemblyElsets; // 800
    inpMSurfaceMap partSurfaces; // 848
    inpMSurfaceMap assemblySurfaces; // 896
    inpCoordMap partNodeMap; // 944
    inpCoordMap assemblyNodeMap; // 1136
    inpElementMap partElemMap; // 1328
    inpElementMap assemblyElemMap; // 1360
    cowListString context;

    // map between instance name and its transformation matrix
    inpTransformationMap assemblyTransformations;
};

#endif  // #ifdef ifrKeywordSequenceIntObj_h