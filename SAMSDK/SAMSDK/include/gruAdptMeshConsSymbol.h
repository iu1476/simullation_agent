#ifndef gruAdptMeshConsSymbol_h
#define gruAdptMeshConsSymbol_h
/* -*- mode: c++ -*- */

//
// Includes
//

// begin local includes

#include <gruSymbol.h>
#include <gruArrowGlyph.h>
#include <omiSingleton.h>

//
// Forward declarations
//

class gdrRenderer;
class g3dRay;


//
// Class definitions
//

class gruAdptMeshConsSymbol : public gruSymbol
{
public:

	enum BC_MASKS {
		FIXED = 0x0000,
		FINITE = 0x4000,
		FIXED_FINITE = 0x8000,
		FINITE_FIXED = 0xC000,
		MIXED_MASK = 0x8000,
		F_MASK = 0xC000,
		TRANS = 0x0001,
		ROT = 0x0002,
		VEL = 0x0004,
		ANG_VEL = 0x0008,
		ACC = 0x0010,
		ANG_ACC = 0x0020,
		BIT_MASK = 0x0FFF,
		SQUARE = 0x10000
	};

	enum BC_TYPE {
		FixedTrans = (FIXED | TRANS),               // 0x0001
		FixedRot = (FIXED | ROT),                 // 0x0002
		FixedTransFixedRot = (FIXED | TRANS | ROT),         // 0x0003

		FixedVel = (FIXED | VEL),                 // 0x0004
		FixedAngVel = (FIXED | ANG_VEL),             // 0x0008
		FixedVelFixedAngVel = (FIXED | VEL | ANG_VEL),       // 0x000C

		FixedAcc = (FIXED | ACC),                 // 0x0010
		FixedAngAcc = (FIXED | ANG_ACC),             // 0x0020
		FixedAccFixedAngAcc = (FIXED | ACC | ANG_ACC),       // 0x0030

		FiniteTrans = (FINITE | TRANS),               // 0x4001
		FiniteRot = (FINITE | ROT),                 // 0x4002
		FiniteTransFiniteRot = (FINITE | TRANS | ROT),         // 0x4003

		FiniteVel = (FINITE | VEL),                // 0x4004
		FiniteAngVel = (FINITE | ANG_VEL),            // 0x4008
		FiniteVelFiniteAngVel = (FINITE | VEL | ANG_VEL),      // 0x400C

		FiniteAcc = (FINITE | ACC),                // 0x4010
		FiniteAngAcc = (FINITE | ANG_ACC),            // 0x4020
		FiniteAccFiniteAngAcc = (FINITE | ACC | ANG_ACC),      // 0x4030

		FiniteTransFixedRot = (FINITE_FIXED | ROT | TRANS),   // 0x8003
		FixedTransFiniteRot = (FIXED_FINITE | ROT | TRANS),   // 0xC003

		FiniteVelFixedAngVel = (FINITE_FIXED | VEL | ANG_VEL), // 0x800C
		FixedVelFiniteAngVel = (FIXED_FINITE | VEL | ANG_VEL), // 0xC00C

		FiniteAccFixedAngAcc = (FINITE_FIXED | ACC | ANG_ACC), // 0x8030
		FixedAccFiniteAngAcc = (FIXED_FINITE | ACC | ANG_ACC),  // 0xC030

		Square = (SQUARE)                           // 0x10000
	};

	// AdptMeshConsSymbols are Yellow by default. 
	gruAdptMeshConsSymbol(BC_TYPE type = FixedTrans);
	gruAdptMeshConsSymbol(const g3dRay&, BC_TYPE type = FixedTrans,
		bool useHighlightColor = false);
	gruAdptMeshConsSymbol(const g3dPoint&, const g3dVector&, BC_TYPE type = FixedTrans,
		bool useHighlightColor = false, bool flip = false);
	gruAdptMeshConsSymbol(const g3dPoint&, const g3dVector&, const g3dVector&,
		BC_TYPE type = FixedTrans, bool useHighlightColor = false,
		bool flip1 = false, bool flip2 = false);
	gruAdptMeshConsSymbol(const g3dPoint&, const float, BC_TYPE type = Square,
		bool useHighlightColor = false);
	gruAdptMeshConsSymbol(const g3dListPoint&, const g3dListVector&, BC_TYPE type = FixedTrans,
		bool useHighlightColor = false);
	gruAdptMeshConsSymbol(const g3dListPoint&, const g3dListVector&, const g3dListVector&,
		BC_TYPE type = FixedTrans, bool useHighlightColor = false);
	gruAdptMeshConsSymbol(const g3dListPoint&, const float, BC_TYPE type = Square,
		bool useHighlightColor = false);

	~gruAdptMeshConsSymbol();

	virtual gruSymbol* Copy() const;

	/////////////////////////
	// Draw methods: 
	void DrawWire(gdrRenderer&, bool viewDynamics) const;

	int GetType() { int i = (int)bcType; return i; }
	virtual void SetPrimaryColor(const g3dColor& c);

private:

	void SetType(int, bool useHighlightColor = false);

	BC_TYPE	    bcType;

	float	    dimension;
	gruArrowGlyph  primaryArrow;
	gruArrowGlyph  secondaryArrow;
};


class gruAdptMeshConsSymbolColor : public omiSingleton<gruAdptMeshConsSymbolColor>
{
	friend class omiSingleton<gruAdptMeshConsSymbolColor>;

public:

	~gruAdptMeshConsSymbolColor();

	const g3dColor& HighlightColor() const { return highlightColor; }

	const g3dColor& DisplacementColor() const { return displColor; }
	const g3dColor& RotationColor() const { return rotationColor; }
	const g3dColor& VelocityColor() const { return velColor; }
	const g3dColor& AngVelocityColor() const { return angVelColor; }
	const g3dColor& AccelerationColor() const { return acclColor; }
	const g3dColor& AngAccelerationColor() const { return angAcclColor; }
	const g3dColor& TemperatureColor() const { return temperatureColor; }

private:

	gruAdptMeshConsSymbolColor();

	g3dColor highlightColor;
	g3dColor displColor;
	g3dColor rotationColor;
	g3dColor velColor;
	g3dColor angVelColor;
	g3dColor acclColor;
	g3dColor angAcclColor;
	g3dColor temperatureColor;
};


#endif  // #ifdef gruAdptMeshConsSymbol_h