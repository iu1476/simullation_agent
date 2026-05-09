/* -*- mode: c++ -*- */
#ifndef asoKDGToolsetClient_h
#define asoKDGToolsetClient_h

//
// SECTION: System includes
//

//
// Begin Local Includes
//
#include <dgbKToolsetClient.h>
#include <omiSingleton.h>
#include <gdyCompositeHitSet.h>
//
// SECTION: Forward Declarations
//
class omuPrimTuple;

// Avoid Multiple Inheritance by aggregating the omiSingleton and
// forwarding to member

//
// SECTION: Class definition
//

class asoKDGToolsetClient : 
	public dgbKToolsetClient,
	public omiSingleton<asoKDGToolsetClient>
{
	friend class omiSingleton<asoKDGToolsetClient>;
	asoKDGToolsetClient();

public:
	~asoKDGToolsetClient();

	// Inherited methods
	virtual void UpdateDisplayGroup();
	virtual void DeleteDisplayGroup();

	void HighlightDGItems(omuPrimTuple&, bool clearHighlights);
	void ClearHighlightDGItems();

	omuPrimitive* PickingExpression();

private:
	gdyCompositeHitSet hitset;
};

#endif // #ifdef asoKDGToolsetClient_h