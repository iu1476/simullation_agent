class aioostream;
/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: prtFPolyLineDots.h
// 
// Description:
//
//    This file contains the definition of the prtFPolyLineDots class.
//
// Author: subbu
// 
//


#ifndef prtFPolyLineDots_h
#define prtFPolyLineDots_h

//
// Includes
//


// Begin local includes

#include <prtFFeature.h>
#include <gslPoint.h>
#include <typTypeTag.h>
#include <idbUtils.h>
#include <clsUid.h>

class ftrFeatureList;
class ftrPrimaryObject;
class gslDot;
class clsClassRegistrar;
class clsReadVisitor;
class clsWriteVisitor;
class gmlToolGeometry;
class gmlCoedgeGI;
//
// Constants
//


//
// Class definition
//

class prtFPolyLineDots : public prtFFeature
{
public:
    // Constructors, Destructor

    prtFPolyLineDots(
        uint pagenum,
        ftrPrimaryObject*, 	// owner part
        gslDot**,                  /// dots
        int,                     // mum_points
        bool,                     /// merge wire 
        bool performBoolean = true); /// create wire without
                                       /// doing boolean if true;


    prtFPolyLineDots(const prtFPolyLineDots&);

    virtual ~prtFPolyLineDots();

    // Copy 
    virtual ftrFeature* Copy() const;

    // Operators 

    prtFPolyLineDots& operator=(const prtFPolyLineDots&);
    bool operator==(const prtFPolyLineDots&) const;
    bool operator!=(const prtFPolyLineDots&) const;

    // Member functions

    bool Regenerate(ftrFeatureList*);
    void PreDelete(bool deleteFromIntermediateGMs,
        bool deletingallfeature);
    void Suppress(bool user_supp);
    bool OK() const;                         // is feature sanity OK?

    void Print(aioostream&) const;                // print details
    void SpecInfo(aioostream&) const;             // Info
    gslDot** GetDots(int& numDots);

    void GetEndDots(const gmlCoedgeGI& coedge,
        const gslDot*& dot1,
        const gslDot*& dot2) const;

    virtual bool RemoveAttachmentsFromGM();
    virtual bool AddSavedAttachmentsToGM();

    // Messaging/database interface

    virtual typTypeTag     DynTypeId() const;

    static typTypeTag      TypeId();


    prtFPolyLineDots* DeepCopy() const
    {
        return (prtFPolyLineDots*)(this->ftrFeature::DeepCopy());
    }


    // Variables.  MUST be declared const since they're public


protected:

private:

    bool       _ok; // 600
    gslDot** _dots; // 608, 76
    int      _num_dots; // 616, 154
    bool       _merge_wire; // 620
    bdoSpace  _space; // 624, 156 Space of the owner Part
    bool       _perform_boolean; // 628
    bool _pre_v66; // 629
    gmlToolGeometry* Wire();

public:

    // Messaging/Database interface
    prtFPolyLineDots(const clsReadVisitor&);
    virtual void DBWrite(const clsWriteVisitor&) const;
    static void InitializeMetadata(clsClassRegistrar&);

private:

    clsUid m_ClsUid;
    clsUid m_DotsClsUid;
};

#endif  // #ifdef prtFPolyLineDots_h
