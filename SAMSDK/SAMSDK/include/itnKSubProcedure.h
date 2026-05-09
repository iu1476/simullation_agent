/* -*- mode: c++ -*- */
#ifndef itnKSubProcedure_h
#define itnKSubProcedure_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: itnKSubProcedure.h
// 

// Includes

// Forward Declarations

class rgnKSelectRegionStep;
class itnKProcedure;

// Begin local includes
#include <QString>
#include <rgnCRegionType.h>
#include <modCSubProcedure.h>

// Class definition

class itnKSubProcedure : public modCSubProcedure
{
public:

    itnKSubProcedure(
        itnKProcedure* proc,
        const QString& objName,
        const QString& stpName,
        bool  onePoint = false
    );

    virtual ~itnKSubProcedure();

    virtual void HighlightRegions() {};

protected:
    rgnKSelectRegionStep* CreateRegionStep(
        int seqNum,
        rgnCRegionTypeEnum filter,
        const QString& pickStepName,
        const QString& selectStepName,
        bool allowUserSetName,
        const QString& prefix
    );

    rgnKSelectRegionStep* CreateRegionStep(
        int seqNum,
        rgnCRegionTypeEnum filter,
        const QString& pickPrompt,
        const QString& selectPrompt,
        const QString& pickOptBtn,
        const QString& pickOptAlias,
        const QString& selectOptBtn,
        const QString& selectOptAlias,
        bool allowUserSetName,
        const QString& prefix
    );

    rgnKSelectRegionStep* CreateRegionStep(
        int seqNum,
        rgnCRegionTypeEnum filter,
        const QString& pickGeomPrompt,
        const QString& pickMeshPrompt,
        const QString& selectPrompt,
        const QString& pickOptBtn,
        const QString& pickOptAlias,
        const QString& selectOptBtn,
        const QString& selectOptAlias,
        bool allowUserSetName,
        const QString& prefix
    );

};

#endif