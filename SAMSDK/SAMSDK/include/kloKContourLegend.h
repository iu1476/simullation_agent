/* -*- mode: c++ -*- */
#ifndef kloKContourLegend_h
#define kloKContourLegend_h

//
// Begin local includes
//
#include <kloKGraphicsBlock.h>
#include <asoKScene.h>
#include <ptsKScene.h>

#include <g3dColor.h>
#include <omiBlkBitVect.h>

//
// Forward declarations
//

class gdrRenderer;

///////////////////////////////////////////////////////////////////////////////
//
// Class definition
//

class kloKContourLegend : public kloKGraphicsBlock
{
public:
	//kloKContourLegend(asoKScene* scene);
	kloKContourLegend(dgpKScene* scene);
	~kloKContourLegend();

	bool Draw(gdrRenderer& renderer, float &minVal, float &maxVal, QString &spectrumName);
	static void DrawScaleS(gdrRenderer& renderer,
		int numColorLevels,
		int numValueLevels,
		const QString& spectrumName,
		float offset,
		float twoOffset,
		float boxOffset,
		float xMaxScale,
		float xMinScale,
		float yMaxScale,
		float yMinScale,
		float &minVal, 
		float &maxVal);


private:
	bool Init(gdrRenderer& renderer, QString &spectrumName);

	void DrawScale(gdrRenderer& renderer, float &minVal, float &maxVal);
	void DrawScaleTickMarks(gdrRenderer& renderer, float &minVal, float &maxVal);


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


	g3dColor textColor; // 440, 110; 444, 111; 448, 112; 452, 113
	g3dColor backColor; // 456, 114; 460, 115; 464, 116; 468, 117



	omiBlkBitVect mdistinctPlies; // 584

	//////////////////
	// Hidden
	kloKContourLegend(const kloKContourLegend&);
	kloKContourLegend& operator=(const kloKContourLegend&);
	int operator==(const kloKContourLegend&) const;
	int operator!=(const kloKContourLegend&) const;
};

#endif // #ifdef kloKContourLegend_h