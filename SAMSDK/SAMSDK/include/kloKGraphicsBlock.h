/* -*- mode: c++ -*- */

#ifndef kloKGraphicsBlock_h
#define kloKGraphicsBlock_h

//
// Begin local includes

#include <QString>
#include <asoKScene.h>
#include <ptsKScene.h>

//
// SECTION: Forward declarations
//
class gdrRenderer;
class g3dColor;
class visKSceneControl;
class sesCCommonCTX;

///////////////////////////////////////////////////////////////////////////////
//
// SECTION: Class definition
//

class kloKGraphicsBlock
{
public:
	virtual ~kloKGraphicsBlock();

protected:
	kloKGraphicsBlock(dgpKScene* scene);
	//kloKGraphicsBlock(asoKScene* scene);
	//kloKGraphicsBlock(ptsKScene* scene);
	
	void ComputeBBox(
		const float xPos,
		const float yPos,
		const float vpWidth,
		const float vpHeight,
		const float bBoxWidth,
		const float bBoxHeight);

	void DrawBackground(
		gdrRenderer& renderer,
		const bool backgroundFilled,
		const g3dColor& backgroundColor,
		const bool drawBBox);

	QString SectionPointLabel(bool useOrient = false);

	float xMinBBox; // 8, 2
	float xMaxBBox; // 12, 3
	float yMinBBox; // 16, 4
	float yMaxBBox; // 20, 5

	dgpKScene* scene;
	//asoKScene* scene = nullptr; // 24, 3
	//ptsKScene* prtScene = nullptr;
	const sesCCommonCTX* commonCTX; // 32, 4

private:

	//////////////////
	// Hidden
	kloKGraphicsBlock(const kloKGraphicsBlock&);
	kloKGraphicsBlock& operator=(const kloKGraphicsBlock&);
	int operator==(const kloKGraphicsBlock&) const;
	int operator!=(const kloKGraphicsBlock&) const;
};

#endif // #ifdef visKGraphicsBlock_h