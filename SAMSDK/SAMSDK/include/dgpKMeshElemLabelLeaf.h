/* -*- mode: c++ -*- */


#ifndef dgpKMeshElemLabelLeaf_h
#define dgpKMeshElemLabelLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>
#include <utlBtreeInt2BitVect.h>
#include <ftrPrimaryObjShortcut.h>

//
// SECTION: Forward declarations
//
class expLeafState;
class dgpKLeafState;
class omuArguments;
class gdyCompositeHitSet;
//
// SECTION: Class definition
//

class dgpKMeshElemLabelLeaf : public expLeaf
{
public:
    dgpKMeshElemLabelLeaf(omuArguments&);
    dgpKMeshElemLabelLeaf(const gdyCompositeHitSet& hitSet,
        const ftrPrimaryObjShortcut& obj);
    dgpKMeshElemLabelLeaf(const dgpKMeshElemLabelLeaf& leaf);
    ~dgpKMeshElemLabelLeaf();

    bool operator==(const expLeaf& rhs);
    bool operator!=(const expLeaf& rhs);

    // Needed to support copying of expression trees
    virtual expLeaf* Copy() const;

    virtual omuPrimitive* AsPrim() const;

    virtual void Process(expLeafState* leafState, expActionEnm);

    virtual bool Update(double current_timestamp,
        expActionEnm action,
        bool allow_update);
    bool StatusChanged(double time_stamp);

    const utlBtreeInt2BitVect& MeshElemIdMap() const { return m_meshElemIdMap; }

private:
    void ProcessArgs(omuArguments&);
    void ProcessHitSet(const gdyCompositeHitSet& hitSet);

    const dgpKMeshElemLabelLeaf& operator=(const dgpKMeshElemLabelLeaf& leaf);

    utlBtreeInt2BitVect m_meshElemIdMap; // 104
    utlBtreeInt2BitVect m_userElemLblMap; // 168
};

#endif // #ifndef dgpKMeshElemLabelLeaf_h 