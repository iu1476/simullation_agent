#ifndef odpCDisplayBodyCTX_h
#define odpCDisplayBodyCTX_h

//
// Begin local includes
//
#include <odpCGenericPlotCTX.h>
#include <odpCCommonCTX.h>

//
// SECTION: Class definition for odpCDisplayBodyCTX
//

class odpCDisplayBodyCTX : public odpCGenericPlotCTX
{
public:
	// Constructors/destructor
	odpCDisplayBodyCTX();
	odpCDisplayBodyCTX(const odpCDisplayBodyCTX&);
	~odpCDisplayBodyCTX();

	// Operators
	bool operator==(const odpCDisplayBodyCTX&) const;
	bool operator!=(const odpCDisplayBodyCTX&) const;
	const odpCDisplayBodyCTX& operator=(const odpCDisplayBodyCTX&);

	// Get methods
	odpCShpVisibleEdgeEnm VisibleEdges() const { return m_visibleEdges; }

	const odpCEdgeFillAttrCTX& EdgeFillAttrCTX() const { return m_edgeFillAttrCTX; }
	const odpCElemShrinkCTX& ElemShrinkCTX() const { return m_elemShrinkCTX; }
	const odpCScaleCoordCTX& ScaleCoordCTX() const { return m_scaleCoordCTX; }
	const odpCTranslCTX& TranslCTX() const { return m_translCTX; }

	// Set methods
	void SetVisibleEdges(odpCShpVisibleEdgeEnm value) { m_visibleEdges = value; }

	void SetEdgeFillAttrCTX(const odpCEdgeFillAttrCTX& value) { m_edgeFillAttrCTX = value; }
	void SetElemShrinkCTX(const odpCElemShrinkCTX& value) { m_elemShrinkCTX = value; }
	void SetScaleCoordCTX(const odpCScaleCoordCTX& value) { m_scaleCoordCTX = value; }
	void SetTranslCTX(const odpCTranslCTX& value) { m_translCTX = value; }

	bool EqualAttributes(const odpCDisplayBodyCTX&) const;

protected:
	odpCShpVisibleEdgeEnm m_visibleEdges;

	odpCEdgeFillAttrCTX m_edgeFillAttrCTX;
	odpCElemShrinkCTX m_elemShrinkCTX;
	odpCScaleCoordCTX m_scaleCoordCTX;
	odpCTranslCTX m_translCTX;
};

#endif /* odpCDisplayBodyCTX_h */