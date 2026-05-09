/* -*- mode: c++ -*- */
#ifndef bmgShpUserOptions_h
#define bmgShpUserOptions_h

//
// Begin local includes
#include <odpCEnums.h>
#include <g3dXForm.h>
#include <g3dColor.h>

//
// SECTION: bmgShpUserOptions class definition
//
class bmgCutField;
class bmgContourColor;

class bmgShpUserOptions
{
public:
	bmgShpUserOptions();
	bmgShpUserOptions(odpCShpRenderStyleEnm  renderStyle,
		odpCShpVisibleEdgeEnm  visibleEdges,
		odpCShpRefinementLevelEnm  refLevel,
		odpCShpScalarUseEnm  scalarUse,
		bool  sweepElementUse,
		float sweepStartAngle,
		float sweepAngle,
		int sweepNumSegment,
		bool  extrudeElementUse,
		float extrudeDepth,
		float extrudeFraction,
		bool  isTranslucencyOn,
		bool  hasARSCAXA);

	// Get methods
	odpCShpRenderStyleEnm RenderStyle()  const { return  renderStyle; }
	odpCShpVisibleEdgeEnm VisibleEdges() const { return  visibleEdges; }
	odpCShpRefinementLevelEnm RefLevel() const { return  refLevel; }
	odpCShpScalarUseEnm ScalarUse()  const { return  scalarUse; }

	bool SendNormal()  const { return  renderStyle == odpC_RENDER_SHADED; }

	const bool& SweepElementUse() const { return  sweepElementUse; }
	float SweepStartAngle() const { return  sweepStartAngle; }
	float SweepAngle()  const { return  sweepAngle; }
	int  SweepNumSegment() const { return  sweepNumSegment; }

	const bool& ExtrudeElementUse() const { return  extrudeElementUse; }
	float ExtrudeDepth()  const { return  extrudeDepth; }
	void  SetExtrudeDepth(float v) { extrudeDepth = v; }
	float ExtrudeFraction() const { return  extrudeFraction; }

	const g3dXForm& InitialTransform()  const { return  initialTransform; }
	const bool& IsTranslucencyOn()  const { return  isTranslucencyOn; }

	const bool& NormalOn()  const { return  normalOn; }
	float ArrowScaleFactor()  const { return  arrowScaleFactor; }
	const g3dColor& ArrowColor()  const { return  arrowColor; }
	odpCArrowHeadEnm ArrowHeadStyle()  const { return  arrowHeadStyle; }
	g3dLineThicknessEnum  ArrowLineThickness()const { return  arrowLineThickness; }

	g3dLineThicknessEnum  CurrentLineThickness() const { return  currentLineThickness; }
	g3dLineStyleEnum  CurrentLineStyle() const { return  currentLineStyle; }
	const g3dColor& CurrentColor()  const { return currentColor; }
	const g3dColor& BGColor() const { return bgColor; }
	const bool& CurrentLightingOn() const { return currentLightingOn; }
	const bool& CurrentDepthTestOn() const { return currentDepthTestOn; }

	const bool& HasARSCAXA() const { return hasARSCAXA; }

	//Cut Data access methods
	const bmgCutField* CutField() const { return cutField; }
	float CutRefValue()  const { return cutRefValue; }
	odpCCutModeEnm  CutMode()  const { return cutMode; }

	//ColorMap access methods
	const bmgContourColor* ContourMap() const { return contourMap; };

	// Set methods
	void SetScalarUse(odpCShpScalarUseEnm val) { scalarUse = val; }
	void SetInitialTransform(g3dXForm val) { initialTransform = val; }
	void SetNormalOn(const bool& val) { normalOn = val; }
	void SetNormalAttributes(float arrowScaleFactorIn,
		const g3dColor& arrowColorIn,
		g3dLineThicknessEnum  arrowLineThicknessIn,
		odpCArrowHeadEnm arrowHeadStyle);

	void SetCurrentColor(const g3dColor& color) { currentColor = color; }
	void SetCurrentRendererAttributes(
		g3dLineStyleEnum  currentLineStyleIn,
		g3dLineThicknessEnum  currentLineThicknessIn,
		const g3dColor& currentColorIn,
		const g3dColor& bgColorIn,
		const bool& currentLightingOnIn,
		const bool& currentDepthTestOnIn);

	void SetRefLevel(odpCShpRefinementLevelEnm level) { refLevel = level; }

	//Cut Data set methods
	void SetCutField(const bmgCutField* field) { cutField = field; }
	void SetCutRefValue(float val) { cutRefValue = val; }
	void SetCutMode(odpCCutModeEnm mode) { cutMode = mode; }
	void SetCut(const bmgCutField* field, float val, odpCCutModeEnm mode)
	{
		cutField = field;
		cutRefValue = val;
		cutMode = mode;
	}
	//ColorMap set methods
	void SetContourMap(const bmgContourColor* map) { contourMap = map; };

protected:

	odpCShpRenderStyleEnm renderStyle; // 0, 0
	odpCShpVisibleEdgeEnm visibleEdges; // 4, 1
	odpCShpRefinementLevelEnm refLevel; // 8, 2
	odpCShpScalarUseEnm scalarUse; // 12, 3

	bool sweepElementUse; // 16
	float sweepAngle; // 20, 5
	float sweepStartAngle; // 24, 6
	int sweepNumSegment; // 28, 7

	bool extrudeElementUse; // 32,
	float extrudeDepth; // 36, 9
	float extrudeFraction;  // 40, 10 not used now

	bool isTranslucencyOn; // 44

	g3dXForm initialTransform; // 48 Need to set explicitly  

	// Normal attributes
	bool normalOn;
	float arrowScaleFactor;
	g3dColor  arrowColor;
	g3dLineThicknessEnum  arrowLineThickness;
	odpCArrowHeadEnm arrowHeadStyle;

	// Current model color and line attributes
	g3dLineStyleEnum  currentLineStyle;
	g3dLineThicknessEnum  currentLineThickness;
	g3dColor  currentColor;
	g3dColor  bgColor;
	bool currentLightingOn;
	bool currentDepthTestOn;

	// Tempory flag to specify that model contains ARS and CAXA elements
	// this will be used to turn sweep off for odpC_ShpARSSegmentsSweep elements
	bool hasARSCAXA;

	//Cut related data
	const bmgCutField* cutField;
	float cutRefValue;
	odpCCutModeEnm cutMode;

	//Contour Color map
	const bmgContourColor* contourMap;
};

#endif /* bmgShpUserOptions_h */