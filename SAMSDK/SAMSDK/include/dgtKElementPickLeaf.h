/* -*- mode: c++ -*- */

#ifndef dgtKElementPickLeaf_h
#define dgtKElementPickLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>
#include <utlBtreeString2Int.h>

//
// SECTION: Forward declarations
//
class expLeafState;
class omuPrimTuple;
class omiBlkBitVect;
class odmModel;

//
// SECTION: Class definition
//

class dgtKElementPickLeaf : public expLeaf
{
public:
	dgtKElementPickLeaf(omuPrimTuple& exp);
	dgtKElementPickLeaf(const dgtKElementPickLeaf& copy);
	~dgtKElementPickLeaf();

	bool operator==(const expLeaf& rhs);
	bool operator!=(const expLeaf& rhs);

	// Needed to support copying of expression trees
	virtual expLeaf* Copy() const;

	virtual omuPrimitive* AsPrim() const;

	void Process(expLeafState* leafState, expActionEnm);

	const utlBtreeString2Int& InstanceMap() const { return m_instanceMap; }
	const omiBlkBitVect* const* ElemMasks() const { return m_elemMasks; }

private:
	const dgtKElementPickLeaf& operator=(const dgtKElementPickLeaf& leaf);

	utlBtreeString2Int m_instanceMap; // 104, 13
	omiBlkBitVect** m_elemMasks; // 120, 15
	const odmModel* m_model; // 128, 16
};

#endif // #ifndef dgtKElementPickLeaf_h