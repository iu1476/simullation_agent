/* -*- mode: c++ -*- */
#ifndef odpCQuaternionCTX_h
#define odpCQuaternionCTX_h

//
// Begin local includes
//
#include <g3dTypes.h>
#include <odpCEnums.h>
#include <QString>

//
// SECTION: Class definition for odpCQuaternionCTX
//

// Definition of quaternion triad context
class odpCQuaternionCTX
{
public:
	odpCQuaternionCTX(bool showTriad);
	odpCQuaternionCTX(const odpCQuaternionCTX&);
	~odpCQuaternionCTX();

	// Operators
	bool operator==(const odpCQuaternionCTX&) const;
	bool operator!=(const odpCQuaternionCTX&) const;
	odpCQuaternionCTX& operator=(const odpCQuaternionCTX&);

	QString BuildCmd(const odpCQuaternionCTX&) const;

	// Get methods
	bool ShowXAxis() const { return showXAxis; }
	const QString& XAxisColor() const { return xAxisColor; }
	bool ShowYAxis() const { return showYAxis; }
	const QString& YAxisColor() const { return yAxisColor; }
	bool ShowZAxis() const { return showZAxis; }
	const QString& ZAxisColor() const { return zAxisColor; }
	float SymbolSize() const { return symbolSize; }
	odpCFreeBodyScaleModeEnm ScaleMode() const { return scaleMode; }
	g3dLineThicknessEnum LineThickness() const { return lineThickness; }
	odpCArrowHeadEnm ArrowHeadStyle() const { return arrowHeadStyle; }

	// Set methods
	void SetShowXAxis(bool value) { showXAxis = value; }
	void SetXAxisColor(const QString& value) { xAxisColor = value; }
	void SetShowYAxis(bool value) { showYAxis = value; }
	void SetYAxisColor(const QString& value) { yAxisColor = value; }
	void SetShowZAxis(bool value) { showZAxis = value; }
	void SetZAxisColor(const QString& value) { zAxisColor = value; }
	void SetSymbolSize(float value) { symbolSize = value; }
	void SetScaleMode(odpCFreeBodyScaleModeEnm value) { scaleMode = value; }
	void SetLineThickness(g3dLineThicknessEnum value) { lineThickness = value; }
	void SetArrowHeadStyle(odpCArrowHeadEnm value) { arrowHeadStyle = value; }

private:
	bool showXAxis;
	QString xAxisColor;
	bool showYAxis;
	QString yAxisColor;
	bool showZAxis;
	QString zAxisColor;
	float symbolSize;
	odpCFreeBodyScaleModeEnm scaleMode;
	g3dLineThicknessEnum lineThickness;
	odpCArrowHeadEnm arrowHeadStyle;

};

#endif /* odpCQuaternionCTX_h */