/* -*- mode: c++ -*- */
#ifndef dgbKToolsetClient_h
#define dgbKToolsetClient_h

//
// Begin Local Includes
//
#include <BasicConstants.h>
#include <omuPrimType.h>
#include <odiKModelShortcut.h>

//
// SECTION: Forward Declarations
//
class omuPrimitive;
class omuPrimTuple;
class expLeafState;
class odmModel;

//
// SECTION: Class definition
//

class dgbKToolsetClient
{
public:
	dgbKToolsetClient(omuObjectToDisplayTypeEnm _clientType);
	virtual ~dgbKToolsetClient();

	// Used to keep track of individual clients in a client list.
	omuObjectToDisplayTypeEnm ClientType() const { return clientType; }

	// These methods must be implemented by the Module 

	virtual void UpdateDisplayGroup() = 0;

	virtual void DeleteDisplayGroup() = 0;

	virtual void HighlightDGItems(omuPrimTuple&, bool clearHighlights = true) = 0;
	virtual void UnhighlightDGItems(omuPrimTuple&);
	virtual void ClearHighlightDGItems() = 0;

	virtual omuPrimitive* PickingExpression() = 0;

	virtual void ExtractElemfromPath(expLeafState*, const cowListString&);

	virtual const odmModel* GetCurrentModel() const;

private:
	omuObjectToDisplayTypeEnm clientType; // 8, 2
};

#endif // #ifdef dgbKToolsetClient_h