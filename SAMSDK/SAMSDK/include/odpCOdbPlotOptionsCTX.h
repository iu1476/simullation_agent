/* -*- mode: c++ -*- */
#ifndef odpCOdbPlotOptionsCTX_h
#define odpCOdbPlotOptionsCTX_h

//
// Begin Local Includes
//
#include <odpCContourCTX.h>
#include <odpCSymbolCTX.h>
#include <odpCOrientCTX.h>
#include <odpCCommonCTX.h>
#include <odpCDisplayBodyCTX.h>
#include <odpCDisplayCTX.h>

//
// SECTION: Class definition
//


class odpCOdbPlotOptionsCTX
{
public:
	odpCOdbPlotOptionsCTX();
	odpCOdbPlotOptionsCTX(const odpCOdbPlotOptionsCTX& context);
	~odpCOdbPlotOptionsCTX();

	const odpCOdbPlotOptionsCTX& operator=(const odpCOdbPlotOptionsCTX& context);
	bool operator==(const odpCOdbPlotOptionsCTX&) const;
	bool operator!=(const odpCOdbPlotOptionsCTX&) const;

	// These two methods are used to track whether the object has been used
	// to create a plot.

	// Get methods
	float FeatureAngle() const { return featureAngle; }
	bool BcSymbolUse() const { return bcSymbolUse; }
	bool BcMagnitudeUse() const { return bcMagnitudeUse; }
	bool BcScalingUse() const { return bcScalingUse; }
	float BcMaxSymbolSF() const { return bcMaxSymbolSF; }

	const odpCContourCTX& ConstContourCTX() const { return contourCTX; }
	const odpCSymbolCTX& ConstSymbolCTX() const { return symbolCTX; }
	const odpCOrientCTX& ConstOrientCTX() const { return orientCTX; }
	const odpCDisplayBodyCTX& ConstDisplayBodyCTX() const { return displayBodyCTX; }

	odpCContourCTX& ContourCTX() { return contourCTX; }
	odpCSymbolCTX& SymbolCTX() { return symbolCTX; }
	odpCOrientCTX& OrientCTX() { return orientCTX; }
	odpCDisplayBodyCTX& DisplayBodyCTX() { return displayBodyCTX; }

	uint ContourCount() const { return contourCTX.ModifyCount(); }
	uint OrientCount() const { return orientCTX.ModifyCount(); }
	uint SymbolCount() const { return symbolCTX.ModifyCount(); }
	uint DisplayBodyShapeCount() const { return displayBodyCTX.ModifyCount(); }

	const odpCCommonCTX& CommonCTX() const { return commonCTX; }
	const odpCCommonCTX& SuperimpCTX() const { return superimpCTX; }
	odpCCommonCTX& CommonCTX() { return commonCTX; }
	odpCCommonCTX& SuperimpCTX() { return superimpCTX; }

	const odpCDisplayCTX& DisplayCTX() const { return displayCTX; }

	// Set methods
	// 
	// methods that modify the object plotted on the screen must 
	// update the modifyCount used in generating display lists
	//
	void SetFeatureAngle(float value) { featureAngle = value; }
	void SetBcSymbolUse(bool flag) { bcSymbolUse = flag; }
	void SetBcMagnitudeUse(bool flag) { bcMagnitudeUse = flag; }
	void SetBcScalingUse(bool flag) { bcScalingUse = flag; }
	void SetBcMaxSymbolSF(float value) { bcMaxSymbolSF = value; }

	void SetContourCTX(const odpCContourCTX& ctx) { contourCTX = ctx; contourCTX.UpdateModifyCount(); }
	void SetSymbolCTX(const odpCSymbolCTX& ctx) { symbolCTX = ctx; symbolCTX.UpdateModifyCount(); }
	void SetOrientCTX(const odpCOrientCTX& ctx) { orientCTX = ctx; orientCTX.UpdateModifyCount(); }
	void SetDisplayBodyCTX(const odpCDisplayBodyCTX& ctx) { displayBodyCTX = ctx; displayBodyCTX.UpdateModifyCount(); }

	void SetCommonCTX(const odpCCommonCTX& ctx) { commonCTX = ctx; commonCTX.UpdateModifyCount(); }
	void SetSuperimpCTX(const odpCCommonCTX& ctx) { superimpCTX = ctx; superimpCTX.UpdateModifyCount(); }

	void SetDisplayCTX(const odpCDisplayCTX& ctx);

private:
	float featureAngle; // 0, 0

	bool bcSymbolUse; // 4 flag for displaying BC symbols

	// The following three members are part of a future development
	// Although they have been declared, they are hidden from the user.
	// The user has no control over the values of these members
	bool bcMagnitudeUse; // 5 flag for displaying BC magnitudes
	bool bcScalingUse; // 6 flag for scaling symbols based on magnitudes
	float bcMaxSymbolSF; // 8, 2 maximum scaling factor for BC symbols

	odpCContourCTX contourCTX; // 16
	odpCSymbolCTX symbolCTX; // 208
	odpCOrientCTX orientCTX; // 592
	odpCDisplayBodyCTX displayBodyCTX; // 704

	odpCCommonCTX commonCTX; // 824
	odpCCommonCTX superimpCTX; // 1240

	odpCDisplayCTX displayCTX; // 1656
};

#endif