/* -*- mode: c++ -*- */

#ifndef dgtKPartElemSetLeaf_h
#define dgtKPartElemSetLeaf_h

//
// Begin local includes
//
#include <expLeaf.h>

#include <cowListString.h>

//
// SECTION: Forward declarations
//
class expLeafState;

//
// SECTION: Class definition
//

class dgtKPartElemSetLeaf : public expLeaf
{
public:
	dgtKPartElemSetLeaf(const cowListString& elemSetList);
	dgtKPartElemSetLeaf(const dgtKPartElemSetLeaf& copy);
	~dgtKPartElemSetLeaf();

	bool operator==(const expLeaf& rhs);
	bool operator!=(const expLeaf& rhs);

	// Needed to support copying of expression trees
	virtual expLeaf* Copy() const;

	virtual omuPrimitive* AsPrim() const;

	void Process(expLeafState* leafState, expActionEnm);

	const cowListString& ElementSetList() const { return m_elemSetList; }

private:
	const dgtKPartElemSetLeaf& operator=(const dgtKPartElemSetLeaf& leaf);

	cowListString m_elemSetList; // 104, 26
};

#endif // #ifndef dgtKPartElemSetLeaf_h