/* -*- mode: c++ -*- */
#ifndef dgpKMeshNodeLabelLeafh
#define dgpKMeshNodeLabelLeafh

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

class dgpKMeshNodeLabelLeaf : public expLeaf
{
public:
	dgpKMeshNodeLabelLeaf(omuArguments& args);
	dgpKMeshNodeLabelLeaf(const gdyCompositeHitSet& hitSet,
		const ftrPrimaryObjShortcut& obj);
	dgpKMeshNodeLabelLeaf(const dgpKMeshNodeLabelLeaf& leaf);
	~dgpKMeshNodeLabelLeaf();

	bool operator==(const expLeaf& rhs);
	bool operator!=(const expLeaf& rhs);

	// Needed to support copying of expression trees
	virtual expLeaf* Copy() const;

	virtual omuPrimitive* AsPrim() const;

	virtual void Process(expLeafState* leafState, expActionEnm);

	virtual bool Update(double currenttimestamp,
		expActionEnm action,
		bool allowupdate);
	bool StatusChanged(double timestamp);

	const utlBtreeInt2BitVect& MeshNodeIdMap() const { return mmeshNodeIdMap; }

private:
	void ProcessArgs(omuArguments&);
	void ProcessHitSet(const gdyCompositeHitSet& hitSet);

	const dgpKMeshNodeLabelLeaf& operator=(const dgpKMeshNodeLabelLeaf& leaf);

	utlBtreeInt2BitVect mmeshNodeIdMap; // 104
	utlBtreeInt2BitVect muserNodeLblMap; // 168
};

#endif // #ifndef dgpKMeshNodeLabelLeaf_h