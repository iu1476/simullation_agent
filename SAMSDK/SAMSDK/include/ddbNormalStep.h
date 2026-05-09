#ifndef ddbNormalStep_h
#define ddbNormalStep_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: resNormalStep.h
//
// Description:
//
// Includes

// Begin local includes
#include <ddbElementClass.h>
#include <ddbPartInstance.h>
#include <ddbSet.h>
#include <ddbFieldDescription.h>
#include <ddbFieldDescriptionContainer.h>
#include <resNormalStepShortcut.h>

// Class definition

class ddbNormalStep
{
public:

    ddbNormalStep(const resNormalStepShortcut&);

    int numberNormal() const;
    ddbFieldDescription Normal(
        int, resDataTypeEnm, resOutputPositionEnm,
        const ddbElementClass&, const ddbPartInstance&, const ddbSet&,
        const QString&, const cowListString&);
    ddbFieldDescription normal(int) const;
    ddbFieldDescription normal(
        resDataTypeEnm, resOutputPositionEnm, int, const ddbElementClass&,
        const ddbPartInstance&, const ddbSet&, const QString&) const;
    ddbFieldDescriptionContainer normal() const;

    resNormalStepShortcut Shortcut() const { return shortcut; }
private:
    resNormalStepShortcut shortcut;
};

#endif 