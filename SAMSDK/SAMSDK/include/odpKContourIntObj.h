/* -*- mode: c++ -*- */
#ifndef odpKContourIntObj_h
#define odpKContourIntObj_h

//
// Begin Local Includes
//
#include <omuInterfaceObj.h>

//
// SECTION: Forward declarations 
//
class odpCContourCTX;

//
// SECTION: Class definition
//

class odpKContourIntObj : public omuInterfaceObj
{
public:
	odpKContourIntObj(const omuShortcut&);
	odpKContourIntObj(const odpKContourIntObj& copy);
	~odpKContourIntObj();

	// used for dynamic typing.
	static const char* TypeName();

	////////////////////
	// Methods on object

	//
	// Get methods
	//
	// Basic tab
	omuPrimitive* GetTickmarkPlotUse();
	omuPrimitive* GetContourStyle();
	omuPrimitive* GetContourMethod();

	// (Color & Style)->Model Edge
	omuPrimitive* GetEdgeColorLineContour();
	omuPrimitive* GetEdgeColorBandedQuiltContour();

	// (Color & Style)->Line tab
	omuPrimitive* GetLineLabelUse();
	omuPrimitive* GetLineLabelFont();
	omuPrimitive* GetLineLabelFrequency();
	omuPrimitive* GetLineAttributes();

	// (Color & Style)->Banded tab
	omuPrimitive* GetContourEdgeUse();
	omuPrimitive* GetContourEdgeColor();
	omuPrimitive* GetContourEdgeStyle();
	omuPrimitive* GetContourEdgeThickness();

	// Other->Labels tab
	omuPrimitive* GetAveragedOrientationDisplay();
	omuPrimitive* GetShowCriticalPlyLabels();
	omuPrimitive* GetContourCriticalPlies();

	// Other->Tickmark plot tab
	omuPrimitive* GetTickmarkAxisLength();
	omuPrimitive* GetTickmarkBaseValue();
	omuPrimitive* GetTickmarkOrientation();
	omuPrimitive* GetTickmarkCurveColor();

protected:
	static void ProcessArgs(omuArguments& args, odpCContourCTX& context);
	virtual const odpCContourCTX& ContourCTX() const = 0;

private:
	//
	// Set methods
	//
	static void SetTickmarkPlotUse(omuArguments& args, odpCContourCTX& context);
	static void SetContourStyle(omuArguments& args, odpCContourCTX& context);
	static void SetContourMethod(omuArguments& args, odpCContourCTX& context);

	static void SetEdgeColorLineContour(omuArguments& args, odpCContourCTX& context);
	static void SetEdgeColorBandedQuiltContour(omuArguments& args, odpCContourCTX& context);

	static void SetLineLabelUse(omuArguments& args, odpCContourCTX& context);
	static void SetLineLabelFont(omuArguments& args, odpCContourCTX& context);
	static void SetLineLabelFrequency(omuArguments& args, odpCContourCTX& context);
	static void SetLineAttributes(omuArguments& args, odpCContourCTX& context);

	static void SetContourEdgeUse(omuArguments& args, odpCContourCTX& context);
	static void SetContourEdgeColor(omuArguments& args, odpCContourCTX& context);
	static void SetContourEdgeStyle(omuArguments& args, odpCContourCTX& context);
	static void SetContourEdgeThickness(omuArguments& args, odpCContourCTX& context);

	static void SetAveragedOrientationDisplay(omuArguments& args, odpCContourCTX& context);
	static void SetShowCriticalPlyLabels(omuArguments& args, odpCContourCTX& context);
	static void SetContourCriticalPlies(omuArguments& args, odpCContourCTX& context);

	static void SetTickmarkAxisLength(omuArguments& args, odpCContourCTX& context);
	static void SetTickmarkBaseValue(omuArguments& args, odpCContourCTX& context);
	static void SetTickmarkOrientation(omuArguments& args, odpCContourCTX& context);
	static void SetTickmarkCurveColor(omuArguments& args, odpCContourCTX& context);

	static void SetDeprecatedArgs(omuArguments&, odpCContourCTX&);
};

#endif // #ifdef odpKContourIntObj_h