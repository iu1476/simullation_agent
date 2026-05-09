/* -*- mode: c++ -*- */
#ifndef ptsKDGToolsetClient_h
#define ptsKDGToolsetClient_h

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

class ptsKDGToolsetClient : 
	public dgbKToolsetClient,
	public omiSingleton<ptsKDGToolsetClient>
{
	friend class omiSingleton<ptsKDGToolsetClient>;
	ptsKDGToolsetClient();

public:
	~ptsKDGToolsetClient();

	// Inherited methods
	virtual void UpdateDisplayGroup();
	virtual void DeleteDisplayGroup();

	void HighlightDGItems(omuPrimTuple&, bool clearHighlights);
	void ClearHighlightDGItems();

	omuPrimitive* PickingExpression();

private:
	gdyCompositeHitSet hitset; // 24
};

#endif // #ifdef ptsKDGToolsetClient_h