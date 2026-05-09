#ifndef visKCoupling_h
#define visKCoupling_h

//
// SECTION: System includes
//

//
// Begin local includes
#include <g3dPoint.h>
#include <QString>

//
// SECTION: Forward declarations
//
class gdrRenderer;
class gruConstraintSymbol;
class gruCouplingSymbol;
class kcoCCoupling;
class visKSceneControl;
class bmgCut;

//
// SECTION: Class definition
//
class visKCoupling
{
public:

	visKCoupling(visKSceneControl* _control);
	~visKCoupling();

	// public methods
	void DrawCouplingSymbols(gdrRenderer&, bool, bool = false);
	void ClearCouplingSymbols();

private:

	// private members
	visKSceneControl* Control; // 0
	const bmgCut* activeCut; // 8, 1
	float cutPosition; // 16, 4
	int couplingSymbolStepId; // 20, 5
	int couplingSymbolFrameId; // 24, 6
	gruConstraintSymbol* pConstraintsDef; // 32, 4
	gruCouplingSymbol* pCouplingsDef; // 40, 5
	gruConstraintSymbol* pConstraintsUndef; // 48, 6
	gruCouplingSymbol* pCouplingsUndef; // 56, 7

	// private methods
	void BuildCouplingSymbolList(
		g3dListPoint&, 
		g3dListPoint&, 
		bool = false
	);

	void visKgetCouplingSymbols(
		g3dListPoint&, 
		g3dListPoint&,
		kcoCCoupling&, 
		bool = false
	);

	QString FirstActiveCutName() const;
};

#endif // #ifdef visKCoupling_h