#ifndef kfdKDrawingUtils_h
#define kfdKDrawingUtils_h

#include <bmeTypes.h>
#include <rgnKDisplayRegion.h>
#include <kfdCAnalyticalField.h>
#include <kfdCDiscreteField.h>
#include <kfdCMappedField.h>


#include <cowMapString2Double.h>

class asoKScene;
class gdyDisplayRep;

class kfdKDrawingUtils
{
public:
	kfdKDrawingUtils(
		const QString&,
		const rgnKDisplayRegion&,
		bmeCType,
		double,
		const asoKScene&,
		rgnKRegion::rgnKDisplayFilter,
		double,
		int,
		bool,
		typTypeTag
	);
	~kfdKDrawingUtils();

public:
	bool Evaluate(bool isScalar);

	bool ArrowGlyphs(
		double,
		g3dListVector,
		g3dListPoint&,
		g3dListPoint&,
		g3dListPoint&,
		g3dListVector&,
		g3dListVector&,
		g3dListVector&
	);

	

	bool ShapeGlyphs(
		double,
		g3dListPoint&,
		g3dListPoint&,
		g3dListPoint&,
		cowListFloat&,
		cowListFloat&
	);

	bool GetDisplayPointsAndArrows(
		const gdyDisplayRep*,
		rgnKRegion::rgnKVector,
		g3dListPoint&,
		g3dListVector&,
		bool
	);

	bool SetDisplayPointsAndArrows(
		const g3dListPoint&,
		const g3dListVector&
	);

	cowListDouble GetVectorFieldData() { return m_VectorValues;}

private:
	bool EvaluateExpressionField();
	bool EvaluateMappedField();
	bool EvaluateDiscreteField(bool isScalar);

private:
	void ScaleValues();

private:
	void GetAnalyticalField(const asoKScene&);
	void GetDiscreteField(const asoKScene&);

private:
	QString m_FieldName; // 0, 0; 8, 1
	QString m_ModelName; // 16, 2; 24, 3
	const rgnKDisplayRegion& m_Region; // 32, 4 
	bmeCType m_EntityType; // 40, 10
	bool m_AlongTagent; // 44
	double m_SymbolSize; // 48, 6
	kfdCAnalyticalFieldCOW m_AnlayticalFieldCOW; // 56
	kfdCDiscreteFieldCOW m_DiscreteFieldCOW; 
	typTypeTag m_FieldTypeId; // 72, 18; 232, 58
	double m_Scale; // 80, 10; 240, 30
	double m_SymbolSpace; // 88, 11; 248, 31
	int m_MinDensity; // 96, 24; 256, 64

	cowListDouble m_ScalarValues; // 104, 26; 264, 66
	cowListDouble m_VectorValues;
	g3dListPoint m_Positions; // 136, 34; 296, 74
	g3dListVector m_Directions; // 168, 42; 328, 82
	cowMapString2Double m_fieldValues;
	// todo,  double;  208, 26
	rgnKRegion::rgnKDisplayFilter m_EntityFilterType; // 216, 54; 376, 94
	

};

#endif