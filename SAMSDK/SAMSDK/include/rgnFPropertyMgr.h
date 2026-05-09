/* -*- mode: c++ -*- */
#ifndef rgnFPropertyMgr_h
#define rgnFPropertyMgr_h

// Begin local includes
#include <omiBlkBitVect.h>
#include <typTypeTag.h>
// End local includes

// Forward declarations
class ftrFeatureList;

//
// Class declaration

class rgnFPropertyMgr
{
public:
    rgnFPropertyMgr(ftrFeatureList* flist);
    ~rgnFPropertyMgr();

    // Clean up all mesh properties
    bool CleanUp();

    // Limit cleanup to a specific type of mesh property
    // (plus any type that occludes the specified type).
    bool CleanUp(typTypeTag featType);

    // For debugging. Print a summary of existing mesh properties.
    void PrintSummary(bool journal = false) const;

private:

    // Copy and assignment not allowed
    rgnFPropertyMgr(const rgnFPropertyMgr&);
    rgnFPropertyMgr& operator=(const rgnFPropertyMgr&);

    void GetFeatures();

    bool CleanProps(uint tp);
    bool CleanPartProps(uint tp);

    //
    // Data members
    //
    ftrFeatureList* _flist;
    omiBlkBitVect _instIdVect, _suppFtrVect;
    omiBlkBitVect _propVect, _partPropVect;
};


#endif  // ifndef rgnFPropertyMgr_h