/* -*- mode: c++ -*- */
#ifndef visKContourLegend_h
#define visKContourLegend_h

//
// Begin local includes
//
#include <visKGraphicsBlock.h>

#include <visCContourCTX.h>
#include <g3dColor.h>
#include <omiBlkBitVect.h>

//
// Forward declarations
//
class visKSceneControl;
class visKSceneState;
class gdrRenderer;

///////////////////////////////////////////////////////////////////////////////
//
// Class definition
//

class visKContourLegend : public visKGraphicsBlock
{
public:
	visKContourLegend(visKSceneControl* control);
	~visKContourLegend();

	bool Draw(gdrRenderer& renderer);
	static void DrawScaleS(gdrRenderer& renderer,
		int numColorLevels,
		int numValueLevels,
		g3dColor outsideLimitsAboveColor,
		g3dColor outsideLimitsBelowColor,
		const QString& spectrumName,
		bool outsideLimSpectrum,
		bool drawBelowBox,
		bool drawAboveBox,
		float offset,
		float twoOffset,
		float boxOffset,
		bool continContour,
		bool contourLine,
		bool contourIso,
		float xMaxScale,
		float xMinScale,
		float yMaxScale,
		float yMinScale,
		const odpCLineAttrVector& lineAttrs);

private:
	bool Init(gdrRenderer& renderer);

	void DrawScale(gdrRenderer& renderer);
	void DrawScaleTickMarks(gdrRenderer& renderer);
	void DrawMinMax(gdrRenderer& renderer);

	bool contourLine; // 40
	bool contourIso; // 41
	visCContourCTX contourPlotCTX; // 48

	float offset; // 376, 94
	float halfOffset; // 380, 95
	float twoOffset; // 384, 96
	float fourOffset; // 388, 97
	float boxOffset; // 392, 98
	float xMinScale; // 396, 99
	float xMaxScale; // 400, 100
	float yMinScale; // 404, 101
	float yMaxScale; // 408, 102

	int numLevels; // 412, 103
	int numColorLevels; // 416, 104
	int numValueLevels; // 420, 105

	bool drawAboveBox; // 424
	bool drawBelowBox; // 425
	bool continContour; // 426
	bool outsideLimSpectrum; // 427
	const visKSceneState* sceneState; // 432, 54

	g3dColor textColor; // 440, 110; 444, 111; 448, 112; 452, 113
	g3dColor backColor; // 456, 114; 460, 115; 464, 116; 468, 117

	// data for min/max display
	float rangeHeight; // 472, 118
	float rangeWidth; // 476, 119
	QString rawMinValueString; // 480, 60; 488, 61
	QString rawMaxValueString; // 496, 62; 504, 63
	QString minPositionString; // 512, 64; 520, 65
	QString maxPositionString; // 528, 66; 536, 67
	QString minPositionStringExt; // 544, 68; 552, 69
	QString maxPositionStringExt; // 560, 70; 568, 71

	bool legendMinUse; // 576
	bool legendMaxUse;  // 577
	bool legendTitleUse; // 578
	omiBlkBitVect mdistinctPlies; // 584

	//////////////////
	// Hidden
	visKContourLegend(const visKContourLegend&);
	visKContourLegend& operator=(const visKContourLegend&);
	int operator==(const visKContourLegend&) const;
	int operator!=(const visKContourLegend&) const;
};

#endif // #ifdef visKContourLegend_h