/* -*- mode: c++ -*- */
#ifndef dgbKDisplayGroupLeaf_h
#define dgbKDisplayGroupLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>
#include <cowListString.h>

//
// SECTION: Forward declarations
//
class expLeafState;
class gdyCompositeHitSet;

//
// SECTION: Class definition
//

class dgbKDisplayGroupLeaf : public expLeaf
{
public:
	dgbKDisplayGroupLeaf(const cowListString& dgList);
	dgbKDisplayGroupLeaf(const dgbKDisplayGroupLeaf& leaf);
	~dgbKDisplayGroupLeaf();

	bool operator==(const expLeaf& rhs);
	bool operator!=(const expLeaf& rhs);

	// Needed to support copying of expression trees
	virtual expLeaf* Copy() const;

	virtual omuPrimitive* AsPrim() const;

	virtual void Process(expLeafState* leafState, expActionEnm);

	const cowListString& DisplayGroupList() const { return dgList; }

	virtual QString LeafRepr() const;

	virtual bool CheckNameValidity(const QString&) const;
	void PopulateHitSet(expLeafState*, gdyCompositeHitSet&);

private:
	const dgbKDisplayGroupLeaf& operator=(const dgbKDisplayGroupLeaf& leaf);

	cowListString dgList; // 104
};

#endif // #ifndef dgbKDisplayGroupLeaf_h