/* -*- mode: c++ -*- */

#ifndef visKGraphicsBlock_h
#define visKGraphicsBlock_h

//
// Begin local includes

#include <QString>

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

class visKGraphicsBlock
{
public:
	virtual ~visKGraphicsBlock();

protected:
	visKGraphicsBlock(visKSceneControl* control);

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

	visKSceneControl* control; // 24, 3
	const sesCCommonCTX* commonCTX; // 32, 4

private:

	//////////////////
	// Hidden
	visKGraphicsBlock(const visKGraphicsBlock&);
	visKGraphicsBlock& operator=(const visKGraphicsBlock&);
	int operator==(const visKGraphicsBlock&) const;
	int operator!=(const visKGraphicsBlock&) const;
};

#endif // #ifdef visKGraphicsBlock_h