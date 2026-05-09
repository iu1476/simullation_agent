/* -*- mode: c++ -*- */
#ifndef rgnKSetViewProc_h
#define rgnKSetViewProc_h

//
// Begin Local Includes
//
#include <rgnKRegionProc.h>
#include <cowListString.h>
#include <gdyCompositeHitSet.h>
#include <omuVarrayPtr.h>
#include <rgnCRegionType.h>
#include <rgnKTypes.h>
//
// Forward Declarations
//
class modCDialogStep;
class modCErrorStep;
class pslPickStep;
class rgnKRegion;

//
// Class definition
//
class rgnKSetViewProc : public rgnKRegionProc
{
public:
    // Constructors, Destructor
    rgnKSetViewProc();
    ~rgnKSetViewProc();

    // Member functions
protected:
    void InstallHook(const omuPrimitive*);
    void StepTerminatedHook(const modCStep&);
    void BackupHook(const modCStep& step);

    void DisplayError(const QString& err_string, int seqNum);

private:
    void StartDialogStep();
    void CollectRegions();
    QString createSetFullName(const ftrFeatureList* flist, const ftrFeatureList* accessor_flist
        , int instId, const ftrFeature* feat);

    // Sorts region by names.
    //
    // eligNames   - Eligible set names.
    // eligTypes   - Eligible set types.
    // sortedName  - Sorted set names.
    // sortedTypes - Sorted set types.
    //
    void SortByNames(const cowListString& eligNames,
        const cowListString& eligTypes,
        cowListString& sortedNames,
        cowListString& sortedTypes);

    ///
// owner_flist    - Owner feature list.
// set_ids        - List of set ids.
// regionType     - Type of region.
// accessor_flist - Accessor feature list.
// instId         - Instance identifier.
// eligNames      - Eligible set names.
// eligTypes      - Eligible set types.
//
    int CountNumEligibleSets(const ftrFeatureList* flist,
        cowListInt& set_ids,
        rgnCRegionTypeEnum     regionType,
        const ftrFeatureList* accessor_flist,
        int                     instId,
        cowListString& eligNames,
        cowListString& eligTypes);

private:
    // Data Members
    int setType; // 1928, 482
    modCDialogStep* setNameStep; // 1936, 242

    pslPickStep* pickStep; // 1944, 243
    modCErrorStep* errorStep; // 1952, 244

    rgnCRegionTypeEnum m_eRegionType; // 464, 116


    // Flags to check for existence of regions and pop-up an error
    // form instead of the RegionListForm
    //
    bool m_eligibleRegionsExist; // 552
    bool m_regionsExist; // 553

    cowListString m_eligibleSetNames; // 560
    cowListString m_eligibleSetTypes; // 592

    bool m_qPickOne = false; // 725
    bool m_allowNativeMesh = true; // 725

    

};
#endif  // #ifdef rgnKSetViewProc_h