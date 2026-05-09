/* -*- mode: c++ -*- */
#ifndef itnKSubEditProcedure_h
#define itnKSubEditProcedure_h

// Includes

// Forward Declarations

class itnKInteractionEditProc;
class kinCInteraction;
class kcoCConstraint;
class modCDialogStep;
class rgnCRegion;
class rgnKRegion;

// Begin local includes

#include <QString>
#include <itnKSubProcedure.h>

// Class definition

class itnKSubEditProcedure : public itnKSubProcedure
{
public:

    itnKSubEditProcedure(itnKProcedure* proc,
        const QString& objName,
        const QString& stpName,
        int seqNo,
        bool singlePoint = false);

    ~itnKSubEditProcedure();

protected:

    rgnKRegion* HighlightRegion(const rgnCRegion& regionRef,
        int level = 1);
    rgnKRegion* DehighlightRegion(rgnKRegion* region,
        int level = 1);

    const kinCInteraction& ConstGetInteraction();
    const kcoCConstraint& ConstGetConstraint();

    // T/F = valid/invalid
    bool CheckRegionValidity(const rgnCRegion& regionRef,
        const QString& createStepName);

    void StartRegionWarningDialogStep(
        int warningStepSeqNo,          // warning step sequence number
        const QString& setName);    // set name ("" = picked region)

    void StartRegionErrorDialogStep(
        int errorStepSeqNo,            // error step sequence number
        const QString& setName);    // set name ("" = picked region)

    // Members

    modCDialogStep* rgnErrorStep;     // region warning/error dialog step
};

#endif