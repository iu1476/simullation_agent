/* -*- mode: c++ -*- */
#ifndef visKContourIntObj_h
#define visKContourIntObj_h

//
// Begin Local Includes
//
#include <odpKContourIntObj.h>

//
// SECTION: Forward declarations 
//
class visCPlotModeCTX;
class visCContourCTX;
class odpCCommonCTX;
class visKScene;

//
// SECTION: Class definition
//

class visKContourIntObj : public odpKContourIntObj
{
public:
	visKContourIntObj(const omuShortcut&, visKScene* scene);
	visKContourIntObj(const visKContourIntObj& copy);
	~visKContourIntObj();

	// used for dynamic typing.
	static const char* TypeName();

	////////////////////
	// Methods on object

	// This really takes the set of Contour 
	omuPrimitive* SetAttributes(omuArguments& args);

	// This checks for arguments consistency.
	void CheckAttributesConsistency(omuArguments& args,
		const visCContourCTX&,
		const odpCCommonCTX&);

	//
	// Get methods
	//

	// Basic tab
	omuPrimitive* GetContourStyle();
	omuPrimitive* GetIntervalType();
	omuPrimitive* GetUniformIntervalNumber();

	// Limits tab
	omuPrimitive* GetMaxAutoComputeUse();
	omuPrimitive* GetAutoComputedMaxValue();
	omuPrimitive* GetMaxValue();
	omuPrimitive* GetMinAutoComputeUse();
	omuPrimitive* GetAutoComputedMinValue();
	omuPrimitive* GetMinValue();
	omuPrimitive* GetIntervalValues();
	omuPrimitive* GetExtrapAver();
	omuPrimitive* GetShowMinLocation();
	omuPrimitive* GetShowMaxLocation();

	// (Color & Style)->Spectrum tab
	omuPrimitive* GetColorSpectrum();
	omuPrimitive* GetColorSpectrumOld();
	omuPrimitive* GetOutsideLimitsBelowColor();
	omuPrimitive* GetOutsideLimitsAboveColor();
	omuPrimitive* GetOutsideLimitsMode();
	omuPrimitive* GetAnimAutoLimits();

	//
	// Set methods
	//
	static omuPrimitive* SetContourStyle(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetIntervalType(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetUniformIntervalNumber(omuArguments& args, visCContourCTX& context);

	static omuPrimitive* SetMaxAutoComputeUse(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetMaxValue(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetMinAutoComputeUse(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetMinValue(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetIntervalValues(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetExtrapAver(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetShowMinLocation(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetShowMaxLocation(omuArguments& args, visCContourCTX& context);

	static omuPrimitive* SetColorSpectrum(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetColorSpectrumOld(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetOutsideLimitsBelowColor(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetOutsideLimitsAboveColor(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetOutsideLimitsMode(omuArguments& args, visCContourCTX& context);
	static omuPrimitive* SetAnimAutoLimits(omuArguments& args, visCContourCTX& context);

	// needed to support cowList of omu primitive cows
	virtual omuPrimitive* Copy() const;

	void SetIsLinking() { isLinking = true; }

private:
	visKScene* scene; // 584, 73
	bool isLinking; // 592

	const visCPlotModeCTX& PlotModeContext() const;
	const visCContourCTX& Context() const;
	virtual const odpCContourCTX& ContourCTX() const;

	void UpdateContext(const visCContourCTX& contourCTX,
		const odpCCommonCTX& commonCTX,
		const odpCCommonCTX& superimpCTX);
};

#endif // #ifdef visKContourIntObj_h