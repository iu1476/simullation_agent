/* -*- mode: c++ -*- */
#ifndef odpCSymbolCTX_h
#define odpCSymbolCTX_h

//
// Begin local includes
//
#include <odpCGenericPlotCTX.h>
#include <odpCQuaternionCTX.h>
#include <g3dTypes.h>
#include <odiCEnums.h>
#include <sesCCanvasEnums.h>

//
// SECTION: Class definition for odpCSymbolCTX
//

class odpCSymbolCTX : public odpCGenericPlotCTX
{
public:
	odpCSymbolCTX();
	odpCSymbolCTX(const odpCSymbolCTX&);
	~odpCSymbolCTX();

	// Operators
	bool operator==(const odpCSymbolCTX&) const;
	bool operator!=(const odpCSymbolCTX&) const;
	const odpCSymbolCTX& operator=(const odpCSymbolCTX&);

	// Get methods
	float ArrowSymbolSize() const { return arrowSymbolSize; }
	odpCFreeBodyScaleModeEnm ArrowScaleMode() const { return arrowScaleMode; }
	g3dLineThicknessEnum VectorLineThickness() const { return vectorLineThickness; }
	odpCArrowHeadEnm VectorArrowHeadStyle() const { return vectorArrowHeadStyle; }
	calCColorMethodEnm VectorColorMethod() const { return vectorColorMethod; }
	const QString& VectorUniformColor()const { return vectorUniformColor; }
	bool VectorPrimaryUse() const { return vectorPrimaryUse; }

	calCColorMethodEnm TensorColorMethod() const { return tensorColorMethod; }
	const QString& TensorMaxPrinColor()const { return tensorMaxPrinColor; }
	const QString& TensorMinPrinColor()const { return tensorMinPrinColor; }
	const QString& TensorMidPrinColor()const { return tensorMidPrinColor; }
	const QString& TensorComp1Color() const { return tensorComp1Color; }
	const QString& TensorComp2Color() const { return tensorComp2Color; }
	const QString& TensorComp3Color() const { return tensorComp3Color; }
	const QString& TensorSelectedPrinColor() const { return tensorSelectedPrinColor; }
	const QString& TensorSelectedDirectColor() const { return tensorSelectedDirectColor; }
	g3dLineThicknessEnum TensorLineThickness() const { return tensorLineThickness; }
	odpCArrowHeadEnm TensorArrowHeadStyle() const { return tensorArrowHeadStyle; }

	bool DrawLabelV() const { return drawLabelV; }
	bool DrawLabelT() const { return drawLabelT; }
	const QString& TextColorV() const { return textColorV; }
	const QString& TextColorT() const { return textColorT; }
	const QString& TextFontV() const { return textFontV; }
	const QString& TextFontT() const { return textFontT; }
	int NumDigitsV() const { return numDigitsV; }
	int NumDigitsT() const { return numDigitsT; }
	sesCLegendNumberFormatEnm NumberFormatV() const { return numberFormatV; }
	sesCLegendNumberFormatEnm NumberFormatT() const { return numberFormatT; }

	const odpCQuaternionCTX& QuaternionCTX() const { return m_quatCTX; }
	odpCQuaternionCTX& QuaternionCTX() { return m_quatCTX; }

	// Set methods
	void SetArrowSymbolSize(float value) { arrowSymbolSize = value; }
	void SetArrowScaleMode(odpCFreeBodyScaleModeEnm value) { arrowScaleMode = value; }
	void SetVectorLineThickness(g3dLineThicknessEnum value) { vectorLineThickness = value; }
	void SetVectorArrowHeadStyle(odpCArrowHeadEnm value) { vectorArrowHeadStyle = value; }
	void SetVectorColorMethod(calCColorMethodEnm value) { vectorColorMethod = value; }
	void SetVectorUniformColor(const QString& value) { vectorUniformColor = value; }
	void SetVectorPrimaryUse(bool value) { vectorPrimaryUse = value; }

	// Set tensor options
	void SetTensorColorMethod(calCColorMethodEnm value) { tensorColorMethod = value; }
	void SetTensorMaxPrinColor(const QString& color) { tensorMaxPrinColor = color; }
	void SetTensorMinPrinColor(const QString& color) { tensorMinPrinColor = color; }
	void SetTensorMidPrinColor(const QString& color) { tensorMidPrinColor = color; }
	void SetTensorComp1Color(const QString& color) { tensorComp1Color = color; }
	void SetTensorComp2Color(const QString& color) { tensorComp2Color = color; }
	void SetTensorComp3Color(const QString& color) { tensorComp3Color = color; }
	void SetTensorSelectedPrinColor(const QString& color) { tensorSelectedPrinColor = color; }
	void SetTensorSelectedDirectColor(const QString& color) { tensorSelectedDirectColor = color; }
	void SetTensorLineThickness(g3dLineThicknessEnum thickness) { tensorLineThickness = thickness; }
	void SetTensorArrowHeadStyle(odpCArrowHeadEnm style) { tensorArrowHeadStyle = style; }

	void SetDrawLabelV(bool val) { drawLabelV = val; }
	void SetDrawLabelT(bool val) { drawLabelT = val; }
	void SetTextColorV(const QString& val) { textColorV = val; }
	void SetTextColorT(const QString& val) { textColorT = val; }
	void SetTextFontV(const QString& val) { textFontV = val; }
	void SetTextFontT(const QString& val) { textFontT = val; }
	void SetNumDigitsV(int val) { numDigitsV = val; }
	void SetNumDigitsT(int val) { numDigitsT = val; }
	void SetNumberFormatV(sesCLegendNumberFormatEnm val) { numberFormatV = val; }
	void SetNumberFormatT(sesCLegendNumberFormatEnm val) { numberFormatT = val; }

	void SetQuaternionCTX(const odpCQuaternionCTX& value) { m_quatCTX = value; }

	bool EqualAttributes(const odpCSymbolCTX&) const;

protected:
	float arrowSymbolSize;
	odpCFreeBodyScaleModeEnm arrowScaleMode;
	g3dLineThicknessEnum vectorLineThickness;
	odpCArrowHeadEnm vectorArrowHeadStyle;
	calCColorMethodEnm vectorColorMethod;
	QString vectorUniformColor;
	bool vectorPrimaryUse;

	// Tensor specific options
	calCColorMethodEnm tensorColorMethod;
	QString tensorMaxPrinColor;
	QString tensorMinPrinColor;
	QString tensorMidPrinColor;
	QString tensorComp1Color;
	QString tensorComp2Color;
	QString tensorComp3Color;
	QString tensorSelectedPrinColor;
	QString tensorSelectedDirectColor;
	g3dLineThicknessEnum tensorLineThickness;
	odpCArrowHeadEnm tensorArrowHeadStyle;

	bool drawLabelV, drawLabelT;
	QString textColorV, textColorT;
	QString textFontV, textFontT;
	int numDigitsV, numDigitsT;
	sesCLegendNumberFormatEnm numberFormatV, numberFormatT;

	odpCQuaternionCTX m_quatCTX;

};

#endif /* odpCSymbolCTX_h */