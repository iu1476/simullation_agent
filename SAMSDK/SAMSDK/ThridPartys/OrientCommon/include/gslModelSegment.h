/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: gslModelSegment.h
// 
// Description:
//
//    This file contains the defintion of the gslModelSegment class.
//
//


#ifndef gslModelSegment_h
#define gslModelSegment_h

//
// Includes
//


// Begin local includes
#include <gslDot.h>
#include <typTypeTag.h>
#include <clsxo1DArrayList.h>
#include <clsIntCOW.h>
#include <clsUid.h>
#include <idbUtils.h>

//
// Constants
//

//
// Class definition
//
class gslModelSegment  
{
public:
// Constructors, Destructor

    gslModelSegment();
    gslModelSegment(const gslDot& p1, const gslDot& p2);
    ~gslModelSegment(){};

// Member functions
    const gslDot& Point1() const;
    const gslDot& Point2() const;
    gslVector Direction() const;
    double Length() const;
    void Regenerate(const ftrFeatureList*);

    // Messaging/database interface
    virtual typTypeTag     DynTypeId() const;
    static typTypeTag      TypeId();

    gslModelSegment* DeepCopy() const 
    {
        return (gslModelSegment*)DDBDeepCopyPtr(this, DynTypeId());
    }

    gslModelSegment(const clsReadVisitor& rv);
    static void* Ctor(clsReadVisitor& rv);
    static void CowDtor(clsIntCOW* cow);
    static void InitializeMetadata(clsClassRegistrar& reg);
    virtual void DBWrite(const clsWriteVisitor& wv) const;

    gslDotCOW point1;
    gslDotCOW point2;

private:
    clsUid m_ClsUid;

};

COWCOW_DECL(gslModelSegment);
CLSxo1DARRAYLIST_DECL(gslModelSegment, gslModelSegmentArray);


omuPrimitive* omuReturnPrim(const gslModelSegment&);

#endif  
