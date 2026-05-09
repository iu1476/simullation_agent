/* -*- mode: c++ -*- */
#ifndef visKDGToolsetClient_h
#define visKDGToolsetClient_h

//
// Begin Local Includes
//
#include <dgbKToolsetClient.h>

//
// SECTION: Forward Declarations
//
class visKScene;
class omuPrimTuple;

//
// SECTION: Class definition
//

class visKDGToolsetClient : public dgbKToolsetClient
{
public:
	visKDGToolsetClient();
	virtual ~visKDGToolsetClient();

	// Inherited methods
	virtual void UpdateDisplayGroup();
	virtual void DeleteDisplayGroup();

	virtual void HighlightDGItems(omuPrimTuple& highlighData, bool clearHighlights);
	virtual void UnhighlightDGItems(omuPrimTuple& unhighlighData);
	virtual void ClearHighlightDGItems();

	virtual omuPrimitive* PickingExpression();

	virtual void ExtractElemfromPath(
		expLeafState*,
		const cowListString&
	);

	virtual const odmModel* GetCurrentModel() const;

	void OnDeleteScene(visKScene* delScene)
	{
		if (prevHighlightedScn == delScene) prevHighlightedScn = 0;
	}
private:
	visKScene* prevHighlightedScn; // 16, 2

};

#endif // #ifdef visKDGToolsetClient_h
