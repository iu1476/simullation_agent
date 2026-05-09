/* -*- mode: c++ -*- */

#ifndef sesKSessionIntObj_h
#define sesKSessionIntObj_h

//
// Begin Local Includes
//
#include <omuExtendableIntObj.h>

//
// Class definition
//

class sesKSessionIntObj : public omuExtendableIntObj<sesKSessionIntObj>
{
public:
    sesKSessionIntObj();

    //  needed to support cow_List of omu primitive cows
    virtual omuPrimitive* Copy() const;

    omuPrimitive* SaveOptions(omuArguments&) const;
    omuPrimitive* LoadOptionsFile(omuArguments&) const;

    //////////////////////////////////////////////////////////////
    // Member functions
    omuPrimitive* AttachedToGui() const;
    omuPrimitive* GetSessionState() const;
    omuPrimitive* GetAutoColors() const;
    omuPrimitive* GetReplayMode() const;
    omuPrimitive* GetJournalOptions() const;
    omuPrimitive* GetMemoryReductionOptions() const;
    omuPrimitive* GetPickOptions() const;
    omuPrimitive* GetTextReprOptions();
    omuPrimitive* GetKernelMemoryLimit() const;
    omuPrimitive* GetKernelMemoryFootprint() const;
    omuPrimitive* GetKernelMaxMemoryFootprint() const;
    omuPrimitive* SetValues(omuArguments&) const;
    omuPrimitive* KernelFragmentationInfo(omuArguments&) const;
    omuPrimitive* KernelMemoryInUse(omuArguments&) const;
};

#endif  // #ifdef sesK_SessionIntObj_h