/* -*- mode: c++ -*- */
#ifndef lbiKUtils_h
#define lbiKUtils_h

// System includes

// Begin local includes
#include <basShortcut.h>
#include <lbiKLabelMap.h>
#include <omiSingleton.h>
#include <typTypeTag.h>
#include <rgnCSpaceDimBits.h>
#include <cowListString.h>
/*todo
#include <dtmKDatum.h>
*/
#include <rgnKRegion.h>


// Forward Declarations
class rgnKSelectRegionStep;
class rgnKSelectSetStep;

// Class Definition
class lbiKUtils : public omiSingleton<lbiKUtils>
{
    friend class omiSingleton<lbiKUtils>;
    lbiKUtils();

public:
    ~lbiKUtils();

    lbiKLabelEnm CheckRegionValidity(
        typTypeTag loadType,
        rgnKSelectRegionStep* regionStep,
        bool& parentShell, 
        bool createLoad = true
    );

    lbiKLabelEnm CheckBoltRegionValidity(
        rgnKSelectRegionStep* regionStep,
        bool createLoad = true
    );
    /*todo
    lbiKLabelEnm CheckAxisValidity(rgnKRegion* region, dtmKDatum* datum,
        bool createLoad = true);
        */
    cowListString ParseHighlightCommand(const QString& cmd);
    void HighlightConnectors(const cowListString&);
    bool SetHasReferencePoint(rgnKSelectSetStep* setStep) const;

private:
    int RegionDimCount(const rgnCDimBits);
    int RegionSpaceCount(const rgnCSpaceBits);
};

// Compute available corms - returns true if region has connector section assign
int lbiKAvailableConnCORM(
    cowListInt& availableCorms,
    const gdyCompositeHitSet* hits,
    const basNewModelShortcut& shortcut
);

#endif // #ifndef lbiKUtils_h
