/* -*- mode: c++ -*- */
///////////////////////////////////////////////////////////////////////////////
//
// File Name: bmgContourColor.h
// 
// Description:
//
//    This file contains the definition of bmgContourColor class
//
//    The bmgContourColor class mainly contains a colorMap with a spectrum 
//    spanning numLevels
//    colorMap[0]  is the belowLimitColor
//    colorMap[1] - colorMap[numLevels] spans the spectrum
//    colorMap[numLevels + 1] is the aboveLimitColor
//    colorMap[numLevels + 2] is the noResultsColor
//

#ifndef bmgContourColor_H
#define bmgContourColor_H

//
// SECTION: System includes
//
//
// Begin local includes
//
#include <g3dColorArray.h>
#include <cowListFloat.h>
//
// SECTION: Forward declarations
//

//
// SECTION: Class definition
//
class bmgContourColor : public g3dColorArray
{
public:
	bmgContourColor() : g3dColorArray() {};
	bmgContourColor(
		float lowValue,
		float highValue,
		float minLowValue,
		float maxHighValue,
		int nLevels,
		g3dColor& noResultsColor,
		g3dColor* colorMap
	);
	virtual ~bmgContourColor();
	g3dColor GetColorFromScalar(float scalar) const;
	unsigned int ColorFromScalar(float scalar) const;
	unsigned int LevelFromScalar(float scalar) const;
	/*
	unsigned int SplitSegment( float scalar0, float scalar1,
				   float *alphas, unsigned int *colors) const;
				   */
				   // Split single segment as 2dim texture would do
	unsigned int SplitSingleSegment(float* scalar0,
		float* scalar1,
		float* coords,
		unsigned int* colors,
		float* cooRds = NULL
	) const;
	// Split single segment: if one node is notSupplied, segment is notSupplied
	/*
	unsigned int SplitSingleSegment( float scalar0,
					 float scalar1,
					 float *coords,
					 unsigned int *colors
				   ) const; */
	unsigned int SplitStripSegment(float scalar0,
		float scalar1,
		float* coords,
		unsigned int* colors
	) const;
	//Hack for displaying edge surface results
	void SetNoResultsColor(const g3dColor& noResultsColor);

	void SetIntervalValues(const cowListFloat& val)
	{
		intervalValues = val;
	}
	void SetUseLog(bool val)
	{
		useLog = val;
	}

protected:
	int numLevels; // 24, 6
	cowListFloat intervalValues; // 32, 8
	bool useLog; // 64
	float maxHighLevel; // 68, 17
	float highLevel; // 72, 18
	float minLowLevel; // 76, 19
	float lowLevel; // 80, 20
	float ratio; // 84, 21
};


inline g3dColor bmgContourColor::GetColorFromScalar(float scalar) const
{
	g3dIntColor colInt;
	colInt.iColor = ColorFromScalar(scalar);
	g3dColor col(static_cast<float>(colInt.bColor[0]) / 255.,
		static_cast<float>(colInt.bColor[1]) / 255.,
		static_cast<float>(colInt.bColor[2]) / 255.,
		static_cast<float>(colInt.bColor[3]) / 255.);
	return col;
}

#endif  // #ifndef bmgCONTOURCOLOR_H