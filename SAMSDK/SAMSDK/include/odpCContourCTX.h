/* -*- mode: c++ -*- */
#ifndef odpCContourCTX_h
#define odpCContourCTX_h

//
// Begin local includes
//
#include <odpCGenericPlotCTX.h>
#include <cowList.h>
#include <g3dTypes.h>

//
// SECTION: odpCLineAttr class definition
//
class odpCLineAttr
{
public:
	odpCLineAttr();
	odpCLineAttr(const g3dMarkerEnum labelStyle,
		const g3dLineStyleEnum lineStyle,
		const g3dLineThicknessEnum lineThickness);
	odpCLineAttr(const odpCLineAttr&);
	~odpCLineAttr();

	// Operators
	const odpCLineAttr& operator=(const odpCLineAttr&);
	bool operator==(const odpCLineAttr&) const;
	bool operator!=(const odpCLineAttr&) const;

	// Get methods
	g3dMarkerEnum LabelStyle() const { return labelStyle; }
	g3dLineStyleEnum LineStyle() const { return lineStyle; }
	g3dLineThicknessEnum LineThickness() const { return lineThickness; }

	// Set methods
	void SetLabelStyle(const g3dMarkerEnum value) { labelStyle = value; }
	void SetLineStyle(const g3dLineStyleEnum value) { lineStyle = value; }
	void SetLineThickness(const g3dLineThicknessEnum value) { lineThickness = value; }

protected:

private:
	g3dMarkerEnum labelStyle; // 0
	g3dLineStyleEnum lineStyle; // 4, 1
	g3dLineThicknessEnum lineThickness; // 8, 2
};


COWLIST_DECL(odpCLineAttr, odpCLineAttrVector);

//
// SECTION: Class definition for odpCContourCTX
//

class odpCContourCTX : public odpCGenericPlotCTX
{
public:
	// Constructors/destructor
	odpCContourCTX();
	odpCContourCTX(const odpCContourCTX&);
	~odpCContourCTX();

	// Operators
	bool operator==(const odpCContourCTX&) const;
	bool operator!=(const odpCContourCTX&) const;
	const odpCContourCTX& operator=(const odpCContourCTX&);

	// Build the command based on difference between this object and newCTX
	QString BuildCmd(const odpCContourCTX& newCTX) const;

	// Get methods
	bool TickmarkPlotUse() const { return tickmarkPlotUse; }
	odpCContourStyleEnm ContourStyLe() const { return contourStyle; }
	bool LineLabelUse() const { return lineLabelUse; }
	const QString& LineLabelFont() const { return lineLabelFont; }
	int LineLabelFrequency() const { return lineLabelFrequency; }
	const odpCLineAttrVector& ConstLineAttrs() const { return lineAttrs; }
	odpCLineAttrVector& LineAttrs() { return lineAttrs; }
	const QString& EdgeColorLineContour() const { return edgeColorLineContour; }
	const QString& EdgeColorBandedQuiltContour() const { return edgeColorBandedQuiltContour; }
	bool ContourEdgeUse() const { return contourEdgeUse; }
	const QString& ContourEdgeColor() const { return contourEdgeColor; }
	g3dLineStyleEnum ContourEdgeStyle() const { return contourEdgeStyle; }
	g3dLineThicknessEnum ContourEdgeThickness() const { return contourEdgeThickness; }
	odpCTickmarkAxisLengthEnm TickmarkAxisLength() const { return tickmarkAxisLength; }
	float TickmarkBaseValue() const { return tickmarkBaseValue; }
	odpCTickmarkOrientationEnm TickmarkOrientation() const { return tickmarkOrientation; }
	const QString& TickmarkCurveColor() const { return tickmarkCurveColor; }
	odpCContourMethodEnm ContourMethod() const { return contourMethod; }
	bool AveragedOrientationDisplay() const { return averagedOrientationDisplay; }
	bool ShowCriticalPlyLabels() const { return showCriticalPlyLabels; }
	bool ContourCriticalPlies() const { return contourCriticalPlies; }

	// Set methods
	void SetTickmarkPlotUse(bool value) { tickmarkPlotUse = value; }
	void SetContourStyLe(odpCContourStyleEnm value) { contourStyle = value; }
	void SetLineLabelUse(bool value) { lineLabelUse = value; }
	void SetLineLabelFont(const QString& value) { lineLabelFont = value; }
	void SetLineLabelFrequency(int value) { lineLabelFrequency = value; }
	void SetLineAttrs(const odpCLineAttrVector& value) { lineAttrs = value; }
	void SetEdgeColorLineContour(QString value) { edgeColorLineContour = value; }
	void SetEdgeColorBandedQuiltContour(QString value) { edgeColorBandedQuiltContour = value; }
	void SetContourEdgeUse(bool value) { contourEdgeUse = value; }
	void SetContourEdgeColor(QString value) { contourEdgeColor = value; }
	void SetContourEdgeStyle(g3dLineStyleEnum value) { contourEdgeStyle = value; }
	void SetContourEdgeThickness(g3dLineThicknessEnum value) { contourEdgeThickness = value; }
	void SetTickmarkAxisLength(odpCTickmarkAxisLengthEnm value) { tickmarkAxisLength = value; }
	void SetTickmarkBaseValue(float value) { tickmarkBaseValue = value; }
	void SetTickmarkOrientation(odpCTickmarkOrientationEnm value) { tickmarkOrientation = value; }
	void SetTickmarkCurveColor(QString value) { tickmarkCurveColor = value; }
	void SetContourMethod(odpCContourMethodEnm value) { contourMethod = value; }
	void SetAveragedOrientationDisplay(bool value) { averagedOrientationDisplay = value; }
	void SetShowCriticalPlyLabels(bool value) { showCriticalPlyLabels = value; }
	void SetContourCriticalPlies(bool value) { contourCriticalPlies = value; }

	bool EqualAttributes(const odpCContourCTX&) const;

protected:
	bool tickmarkPlotUse; // 16
	odpCContourStyleEnm contourStyle; // 20, 5
	bool lineLabelUse; // 24
	QString lineLabelFont; // 32, 4; 40, 5
	int lineLabelFrequency; // 48, 12
	odpCLineAttrVector lineAttrs; // 56, 14 length is equal to # intervals
	QString edgeColorLineContour; // 88, 11; 96, 12
	QString edgeColorBandedQuiltContour; // 104, 13; 112, 14
	bool contourEdgeUse; // 120
	QString contourEdgeColor; // 128, 16; 136, 17
	g3dLineStyleEnum contourEdgeStyle; // 144, 36
	g3dLineThicknessEnum contourEdgeThickness; // 148, 37
	odpCTickmarkAxisLengthEnm tickmarkAxisLength; // 152, 38
	float tickmarkBaseValue; // 156, 39
	odpCTickmarkOrientationEnm tickmarkOrientation; // 160, 40
	QString tickmarkCurveColor; // 168, 21; 176, 22

	odpCContourMethodEnm contourMethod; // 184, 46
	bool averagedOrientationDisplay; // 188
	bool showCriticalPlyLabels; // 189
	bool contourCriticalPlies; // 190

private:
};

#endif /* odpCContourCTX_h */