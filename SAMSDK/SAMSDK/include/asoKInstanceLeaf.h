/* -*- mode: c++ -*- */

#ifndef asoKInstanceLeaf_h
#define asoKInstanceLeaf_h

//
// Begin local includes
//

#include <expLeaf.h>

#include <omiBlkBitVect.h>

//
// SECTION: Forward declarations
//
class omuArguments;
class expLeafState;
class dgpKLeafState;

//
// SECTION: Class definition
//

class asoKInstanceLeaf : public expLeaf
{
public:
	asoKInstanceLeaf(const omuShortcut& poSC);
	asoKInstanceLeaf(omuArguments&);
	asoKInstanceLeaf(const asoKInstanceLeaf&);
	~asoKInstanceLeaf();

	bool operator==(const expLeaf& rhs);
	bool operator!=(const expLeaf& rhs);

	virtual expLeaf* Copy() const;

	virtual omuPrimitive* AsPrim() const;

	virtual void Process(expLeafState* leafState, expActionEnm);

	void AppendId(int instId) { m_instIds.SetBit(instId); }

	const omiBlkBitVect& InstIds() const { return m_instIds; }

private:

	void ProcessArgs(omuArguments&);

	omiBlkBitVect m_instIds; // 104

	asoKInstanceLeaf();
	const asoKInstanceLeaf& operator=(const asoKInstanceLeaf& leaf);
};

#endif // #ifndef asoKInstanceLeaf_h