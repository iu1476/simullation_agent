/* -*- mode: c++ -*- */
#ifndef skcConstraintDisplay_h
#define skcConstraintDisplay_h

// Begin local includes

#include <cowListInt.h>
#include <gslVector.h>

//End local includes

class skcPDO;
class skcGeom;
class skcConstraint;
class skcEntity;
class gslPoint;
class gdrRenderer;

//
// Class definitions/


class skcConstraintDisplay
{
public:
	skcConstraintDisplay(skcPDO* pdo);

	void DrawConstraint(gdrRenderer& renderer,
		const skcConstraint* con) const;

	void DrawParallelSymbol(gdrRenderer& renderer,
		const skcGeom* geom1,
		const skcGeom* geom2,
		const skcConstraint* cons)const;

	void DrawEqualLengthSymbol(gdrRenderer& renderer,
		const skcGeom* geom1,
		const skcGeom* geom2,
		const skcConstraint* cons)const;

	void DrawEqualLengthSymbol(gdrRenderer& renderer,
		const gslPoint& pnt,
		gslVector tangent)const;

	void DrawTangentSymbol(gdrRenderer& renderer,
		const skcGeom* geom1,
		const skcGeom* geom2)const;

	void DrawTangentSymbol(gdrRenderer& renderer,
		const gslPoint& pnt,
		gslVector tangent)const;

	void DrawPerpendicularSymbol(gdrRenderer& renderer,
		const skcGeom* geom1,
		const skcGeom* geom2)const;

	void DrawFixedSymbol(gdrRenderer& renderer,
		const skcEntity& entity,
		const skcConstraint* con)const;

	void DrawCoincidentSymbol(gdrRenderer& renderer,
		const skcEntity* entity1,
		const skcEntity* entity2)const;

	void DrawConcentricSymbol(gdrRenderer& renderer,
		const skcEntity* entity1,
		const skcEntity* entity2)const;

	void DrawEqualRadiusSymbol(gdrRenderer& renderer,
		const skcGeom* entity1,
		const skcGeom* entity2)const;
	void DrawSymmetrySymbol(gdrRenderer& renderer,
		const skcEntity* entity1,
		const skcEntity* entity2,
		const skcConstraint* cons)const;

	void DrawMidpointSymbol(gdrRenderer& renderer,
		const skcEntity* entity)const;

	void DrawSquare(gdrRenderer& renderer,
		const gslPoint& base,
		const gslVector& vec1, // normalized
		const gslVector& vec2)const; // normalized

private:
	bool OffsetSymbolIfNeeded(gdrRenderer& renderer,
		const skcGeom* geom,
		const skcConstraint* con,
		gslPoint& location,
		const gslVector& offsetDir,
		bool onGeom)const;

	skcPDO* _pdo; // 0, 0
	cowListInt numSymbolsOnGeom;
};

#endif