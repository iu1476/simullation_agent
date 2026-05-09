/* -*- mode: c++ -*- */
#ifndef odpCCommonCTX_h
#define odpCCommonCTX_h

//
// Begin local includes
//
#include <QString>
#include <odpCGenericPlotCTX.h>
#include <odiCEnums.h>
#include <g3dTypes.h>

//
// SECTION: Forward declarations
//

class odpCXYZReal32
{
public:
	float x; // 0
	float y; // 4, 1
	float z; // 8, 2

	odpCXYZReal32()
		:	x(0.0f),
			y(0.0f),
			z(0.0f)
	{}
	odpCXYZReal32(
		float xVal,
		float yVal,
		float zVal)
		: x(xVal),
		y(yVal),
		z(zVal)
	{}
	odpCXYZReal32(const odpCXYZReal32& copy)
		: x(copy.x),
		y(copy.y),
		z(copy.z)
	{}
	odpCXYZReal32& operator=(const odpCXYZReal32& copy)
	{
		if (&copy == this) {
			return *this;
		}

		x = copy.x;
		y = copy.y;
		z = copy.z;
		return *this;
	}

	odpCXYZReal32& operator*=(float scale)
	{
		x *= scale;
		y *= scale;
		z *= scale;

		return *this;
	}

	bool operator==(const odpCXYZReal32& rhs) const
	{
		return (x == rhs.x && y == rhs.y && z == rhs.z);
	}
	bool operator!=(const odpCXYZReal32& rhs) const
	{
		return !(*this == rhs);
	}
};

//
// SECTION: odpCDeformedMagCTX class definition
//
class odpCDeformedMagCTX
{
public:
	// Constructors
	odpCDeformedMagCTX();
	odpCDeformedMagCTX(const odpCDeformedMagModeEnm mode,
		const float uniform,
		const odpCXYZReal32& nonuniform);
	odpCDeformedMagCTX(const odpCDeformedMagCTX& context);
	~odpCDeformedMagCTX();

	// Operators
	const odpCDeformedMagCTX& operator=(const odpCDeformedMagCTX& context);
	bool operator==(const odpCDeformedMagCTX&) const;
	bool operator!=(const odpCDeformedMagCTX&) const;

	// Get methods
	odpCDeformedMagModeEnm Mode() const { return mode; }
	float Uniform() const { return uniform; }
	odpCXYZReal32 Nonuniform() const { return nonuniform; }

	// Set methods
	void SetMode(const odpCDeformedMagModeEnm value) { mode = value; }
	void SetUniform(const float value) { uniform = value; }
	void SetNonuniform(const odpCXYZReal32& value) { nonuniform = value; }

	// Set default value for specified scale 
	void Update(float dMag);

	void getValue(odpCXYZReal32& value, float autoVal) const;

protected:

private:
	odpCDeformedMagModeEnm mode; // 0, 0
	float uniform; // 4, 1
	odpCXYZReal32 nonuniform; // 8, 2; 12, 3; 16, 4
};


//
// SECTION: odpCDeformedOffsetCTX class definition
//

class odpCDeformedOffsetCTX
{
public:
	odpCDeformedOffsetCTX();
	odpCDeformedOffsetCTX(const odpCDeformedOffsetModeEnm mode,
		const float uniform,
		const odpCXYZReal32& nonuniform);
	odpCDeformedOffsetCTX(const odpCDeformedOffsetCTX& context);
	~odpCDeformedOffsetCTX();

	// Operators
	const odpCDeformedOffsetCTX& operator=(const odpCDeformedOffsetCTX&);
	bool operator==(const odpCDeformedOffsetCTX&) const;
	bool operator!=(const odpCDeformedOffsetCTX&) const;

	// Get methods
	odpCDeformedOffsetModeEnm Mode() const { return mode; }
	float Uniform() const { return uniform; }
	odpCXYZReal32 Nonuniform() const { return nonuniform; }
	void GetOffSetValues(float offSetValue[3]) const;

	// Set methods
	void SetMode(const odpCDeformedOffsetModeEnm value) { mode = value; }
	void SetUniform(const float value) { uniform = value; }
	void SetNonuniform(const odpCXYZReal32& value) { nonuniform = value; }

protected:

private:
	odpCDeformedOffsetModeEnm mode;  // 0, 0
	float uniform; // 4, 1
	odpCXYZReal32 nonuniform; // 8, 2; 12, 3; 16, 4
};

//
// SECTION: odpCEdgeFillAttrCTX class definition
//
class odpCEdgeFillAttrCTX
{
public:
	odpCEdgeFillAttrCTX();
	odpCEdgeFillAttrCTX(const QString& _wfHdColor,
		const QString& _flSdColor,
		const g3dLineStyleEnum _lineStyle,
		const g3dLineThicknessEnum _lineThickness,
		const QString& _fillColor,
		const bool _overrideColor);
	odpCEdgeFillAttrCTX(const odpCEdgeFillAttrCTX&);
	~odpCEdgeFillAttrCTX();

	// Operators
	const odpCEdgeFillAttrCTX& operator=(const odpCEdgeFillAttrCTX&);
	bool operator==(const odpCEdgeFillAttrCTX&) const;
	bool operator!=(const odpCEdgeFillAttrCTX&) const;

	// Get methods
	const QString& WfHdColor() const { return wfHdColor; }
	const QString& FlSdColor() const { return flSdColor; }
	g3dLineStyleEnum ModelLineStyle() const { return lineStyle; }
	g3dLineThicknessEnum ModelLineThickness() const { return lineThickness; }
	const QString& FillColor() const { return fillColor; }
	bool OverrideColor() const { return overrideColor; }

	// Set methods
	void SetWfHdColor(const QString& value) { wfHdColor = value; }
	void SetFlSdColor(const QString& value) { flSdColor = value; }
	void SetLineStyle(const g3dLineStyleEnum value) { lineStyle = value; }
	void SetLineThickness(const g3dLineThicknessEnum value) { lineThickness = value; }
	void SetOverrideColor(const bool value) { overrideColor = value; }
	void SetFillColor(QString value) { fillColor = value; }

protected:

private:
	QString wfHdColor; // 0, 0; 8, 1
	QString flSdColor; // 16, 2; 24, 3
	g3dLineStyleEnum lineStyle; // 32, 8
	g3dLineThicknessEnum lineThickness; // 36, 9
	QString fillColor; // 40, 5; 48, 6
	bool overrideColor; // 56
};

//
// SECTION: odpCElemNodeLabelCTX class definition
//
class odpCElemNodeLabelCTX
{
public:
	odpCElemNodeLabelCTX();
	odpCElemNodeLabelCTX(const odpCElemNodeLabelCTX&);
	~odpCElemNodeLabelCTX();

	// Operators
	const odpCElemNodeLabelCTX& operator=(const odpCElemNodeLabelCTX&);
	bool operator==(const odpCElemNodeLabelCTX&) const;
	bool operator!=(const odpCElemNodeLabelCTX&) const;

	// Get methods
	const QString& Font() const { return font; }
	const QString& ConnectorFont() const { return connectorFont; }
	bool ElemLabelUse() const { return elemLabelUse; }
	const QString& ElemLabelColor() const { return elemLabelColor; }
	bool FaceLabelUse() const { return faceLabelUse; }
	const QString& FaceLabelColor() const { return faceLabelColor; }
	bool NodeLabelUse() const { return nodeLabelUse; }
	const QString& NodeLabelColor() const { return nodeLabelColor; }
	bool NodeSymbolUse() const { return nodeSymbolUse; }
	g3dMarkerEnum NodeSymbolType() const { return nodeSymbolType; }
	const QString& NodeSymbolColor() const { return nodeSymbolColor; }
	g3dMarkerSizeEnum NodeSymbolSize() const { return nodeSymbolSize; }

	// Set methods
	void SetFont(const QString& value) { font = value; }
	void SetConnectorFont(const QString& value) { connectorFont = value; }
	void SetElemLabelUse(const bool value) { elemLabelUse = value; }
	void SetElemLabelColor(const QString value) { elemLabelColor = value; }
	void SetFaceLabelUse(const bool value) { faceLabelUse = value; }
	void SetFaceLabelColor(const QString value) { faceLabelColor = value; }
	void SetNodeLabelUse(const bool value) { nodeLabelUse = value; }
	void SetNodeLabelColor(const QString value) { nodeLabelColor = value; }
	void SetNodeSymbolUse(const bool value) { nodeSymbolUse = value; }
	void SetNodeSymbolType(const g3dMarkerEnum value) { nodeSymbolType = value; }
	void SetNodeSymbolColor(const QString value) { nodeSymbolColor = value; }
	void SetNodeSymbolSize(const g3dMarkerSizeEnum value) { nodeSymbolSize = value; }

protected:

private:
	QString font; // 0, 0; 8, 1
	QString connectorFont; // 16, 2; 24, 3
	bool elemLabelUse; // 32
	QString elemLabelColor; // 40, 5; 48, 6
	bool faceLabelUse; // 56
	QString faceLabelColor; // 64, 8; 72, 9
	bool nodeLabelUse; // 80
	QString nodeLabelColor; // 88, 11; 96, 12
	bool nodeSymbolUse; // 104
	g3dMarkerEnum nodeSymbolType; // 108, 27
	QString nodeSymbolColor; // 112, 14; 120, 15
	g3dMarkerSizeEnum nodeSymbolSize; // 128, 32
};

//
// SECTION: odpCElemShrinkCTX class definition
//
class odpCElemShrinkCTX
{
public:
	odpCElemShrinkCTX();
	odpCElemShrinkCTX(const bool use,
		const float factor);
	odpCElemShrinkCTX(const odpCElemShrinkCTX&);
	~odpCElemShrinkCTX();

	// Operators
	const odpCElemShrinkCTX& operator=(const odpCElemShrinkCTX&);
	bool operator==(const odpCElemShrinkCTX&) const;
	bool operator!=(const odpCElemShrinkCTX&) const;

	// Get methods
	bool Use() const { return use; }
	float Factor() const { return factor; }

	// Set methods
	void SetUse(const	bool value) { use = value; }
	void SetFactor(const float value) { factor = value; }

protected:

private:
	bool use; // 0, 0
	float factor; // 4, 1
};

//
// SECTION: odpCScaleCoordCTX class definition
//
class odpCScaleCoordCTX
{
public:
	odpCScaleCoordCTX();
	odpCScaleCoordCTX(const bool Use,
		const odpCXYZReal32& factors);
	odpCScaleCoordCTX(const odpCScaleCoordCTX&);
	~odpCScaleCoordCTX();

	// Operators
	const odpCScaleCoordCTX& operator=(const odpCScaleCoordCTX&);
	bool operator==(const odpCScaleCoordCTX&) const;
	bool operator!=(const odpCScaleCoordCTX&) const;

	// Get methods
	bool Use() const { return use; }
	odpCXYZReal32 Factors() const { return factors; }

	// Set methods
	void SetUse(const bool value) { use = value; }
	void SetFactors(const odpCXYZReal32& value) { factors = value; }

protected:

private:
	bool use; // 0
	odpCXYZReal32 factors; // 4, 1; 8, 2; 12, 3
};

//
// SECTION: odpCNormalCTX class definition
//
class odpCNormalCTX
{
public:
	odpCNormalCTX();
	odpCNormalCTX(bool use,
		odpCNormalDisplayEnm normalDisplay,
		QString shellAndSurfaceColor,
		QString beamSectionN1Color,
		QString beamSectionN2Color,
		QString beamSectionTangentColor,
		odpCArrowDisplayLengthEnm arrowLength,
		g3dLineThicknessEnum lineThickness,
		odpCArrowHeadEnm arrowHeadStyle);
	odpCNormalCTX(const odpCNormalCTX&);
	~odpCNormalCTX();

	// Operators
	const odpCNormalCTX& operator=(const odpCNormalCTX&);
	bool operator==(const odpCNormalCTX&) const;
	bool operator!=(const odpCNormalCTX&) const;

	// Get methods
	bool Use() const { return use; }
	odpCNormalDisplayEnm NormalDisplay() const { return normalDisplay; }
	const QString& ShellAndSurfaceColor() const { return shellAndSurfaceColor; }
	const QString& BeamSectionN1Color() const { return beamSectionN1Color; }
	const QString& BeamSectionN2Color() const { return beamSectionN2Color; }
	const QString& BeamSectionTangentColor() const { return beamSectionTangentColor; }
	odpCArrowDisplayLengthEnm ArrowLength() const { return arrowLength; }
	g3dLineThicknessEnum LineThickness() const { return lineThickness; }
	odpCArrowHeadEnm ArrowHeadStyle() const { return arrowHeadStyle; }

	// Set methods
	void SetUse(const bool val) { use = val; }
	void SetNormalDisplay(const odpCNormalDisplayEnm val) { normalDisplay = val; }
	void SetShellAndSurfaceColor(const QString val) { shellAndSurfaceColor = val; }
	void SetBeamSectionN1Color(const QString val) { beamSectionN1Color = val; }
	void SetBeamSectionN2Color(const QString val) { beamSectionN2Color = val; }
	void SetBeamSectionTangentColor(const QString val) { beamSectionTangentColor = val; }
	void SetArrowLength(const odpCArrowDisplayLengthEnm val) { arrowLength = val; }
	void SetLineThickness(const g3dLineThicknessEnum val) { lineThickness = val; }
	void SetArrowHeadStyle(const odpCArrowHeadEnm val) { arrowHeadStyle = val; }

protected:

private:
	bool use; // 0
	odpCNormalDisplayEnm normalDisplay; // 4, 1
	QString shellAndSurfaceColor; // 8, 1; 16, 2
	QString beamSectionN1Color; // 24, 3; 32, 4
	QString beamSectionN2Color; // 40, 5; 48, 6
	QString beamSectionTangentColor; // 56, 7; 64, 8
	odpCArrowDisplayLengthEnm arrowLength; // 72, 18
	g3dLineThicknessEnum lineThickness; // 76, 19
	odpCArrowHeadEnm arrowHeadStyle; // 80, 20
};

//
// SECTION: odpCTranslCTX class definition
//
class odpCTranslCTX
{
public:
	odpCTranslCTX();
	odpCTranslCTX(const bool use,
		const float factor);
	odpCTranslCTX(const odpCTranslCTX&);
	~odpCTranslCTX();

	// Operators
	const odpCTranslCTX& operator=(const odpCTranslCTX&);
	bool operator==(const odpCTranslCTX&) const;
	bool operator!=(const odpCTranslCTX&) const;

	// Get methods
	bool Use() const { return use; }
	float Factor() const { return factor; }

	// Set methods
	void SetUse(const bool value) { use = value; }
	void SetFactor(const float value) { factor = value; }

private:
	bool use; // 0
	float factor; // 4, 1
};

class odpCAnnotateCntrlCTX
{
public:
	odpCAnnotateCntrlCTX();
	odpCAnnotateCntrlCTX(const odpCAnnotateCntrlCTX&);
	~odpCAnnotateCntrlCTX();

	// Operators
	const odpCAnnotateCntrlCTX& operator=(const odpCAnnotateCntrlCTX&);
	bool operator==(const odpCAnnotateCntrlCTX&) const;
	bool operator!=(const odpCAnnotateCntrlCTX&) const;

public:
	QString AnnotateColor() const { return color; }
	QString AnnotateFont() const { return font; }
	void SetAnnotateColor(const QString& value) { color = value; }
	void SetAnnotateFont(const QString& value) { font = value; }

private:
	QString color; // 0, 0; 8, 1
	QString font; // 16, 2; 24, 3
};

class odpCCommonCTX : public odpCGenericPlotCTX
{
public:
	odpCCommonCTX();
	odpCCommonCTX(const odpCCommonCTX&);
	~odpCCommonCTX();

	// Operators
	bool operator==(const odpCCommonCTX&) const;
	bool operator!=(const odpCCommonCTX&) const;
	const odpCCommonCTX& operator=(const odpCCommonCTX&);

	// Get methods
	odpCShpRenderStyleEnm RenderStyle() const { return m_renderStyle; }
	odpCShpVisibleEdgeEnm VisibleEdges() const { return m_visibleEdges; }

	const odpCEdgeFillAttrCTX& EdgeFillAttrCTX() const { return m_edgeFillAttrCTX; }
	const odpCElemNodeLabelCTX& ElemNodeLblCTX() const { return m_elemNodeLabelCTX; }
	const odpCAnnotateCntrlCTX& AnnotateCntrlCTX() const { return m_annotateCntrlCTX; }
	const odpCElemShrinkCTX& ElemShrinkCTX() const { return m_elemShrinkCTX; }
	const odpCScaleCoordCTX& ScaleCoordCTX() const { return m_scaleCoordCTX; }
	const odpCTranslCTX& TranslCTX() const { return m_translCTX; }
	const odpCDeformedMagCTX& DeformedMagCTX() const { return m_deformedMagCTX; }
	const odpCDeformedOffsetCTX& DeformedOffsetCTX() const { return m_deformedOffsetCTX; }
	const odpCNormalCTX& NormalCTX() const { return m_normalCTX; }

	odpCEdgeFillAttrCTX& EdgeFillAttrCTX() { return m_edgeFillAttrCTX; }
	odpCElemNodeLabelCTX& ElemNodeLblCTX() { return m_elemNodeLabelCTX; }
	odpCTranslCTX& TranslCTX() { return m_translCTX; }
	odpCDeformedMagCTX& DeformedMagCTX() { return m_deformedMagCTX; }

	// Set methods
	void SetRenderStyle(odpCShpRenderStyleEnm value) { m_renderStyle = value; }
	void SetVisibleEdges(odpCShpVisibleEdgeEnm value) { m_visibleEdges = value; }

	void SetEdgeFillAttrCTX(const odpCEdgeFillAttrCTX& value) { m_edgeFillAttrCTX = value; }
	void SetElemNodeLblCTX(const odpCElemNodeLabelCTX& value) { m_elemNodeLabelCTX = value; }
	void SetAnnotateCntrlCTX(const odpCAnnotateCntrlCTX& value) { m_annotateCntrlCTX = value; }
	void SetElemShrinkCTX(const odpCElemShrinkCTX& value) { m_elemShrinkCTX = value; }
	void SetScaleCoordCTX(const odpCScaleCoordCTX& value) { m_scaleCoordCTX = value; }
	void SetTranslCTX(const odpCTranslCTX& value) { m_translCTX = value; }
	void SetDeformedMagCTX(const odpCDeformedMagCTX& value) { m_deformedMagCTX = value; }
	void SetDeformedOffsetCTX(const odpCDeformedOffsetCTX& value) { m_deformedOffsetCTX = value; }
	void SetNormalCTX(const odpCNormalCTX& value) { m_normalCTX = value; }

	bool EqualAttributes(const odpCCommonCTX& ctx) const;

private:
	odpCShpRenderStyleEnm m_renderStyle; // 16, 4
	odpCShpVisibleEdgeEnm m_visibleEdges; // 20, 5

	odpCEdgeFillAttrCTX m_edgeFillAttrCTX; // 24
	odpCElemNodeLabelCTX m_elemNodeLabelCTX; // 88
	odpCAnnotateCntrlCTX m_annotateCntrlCTX; // 224
	odpCElemShrinkCTX m_elemShrinkCTX; // 256
	odpCScaleCoordCTX m_scaleCoordCTX; // 264
	odpCTranslCTX m_translCTX; // 280
	odpCDeformedMagCTX m_deformedMagCTX; // 288
	odpCDeformedOffsetCTX m_deformedOffsetCTX; // 308
	odpCNormalCTX m_normalCTX; // 328
};


#endif /* odpCCommonCTX_h */