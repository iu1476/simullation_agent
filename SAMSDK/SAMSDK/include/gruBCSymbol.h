#ifndef gruBCSymbol_h
#define gruBCSymbol_h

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

class gruBCSymbol : public gruSymbol
{
public:

    enum BCMASKS 
    {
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

    enum BCTYPE 
    {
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

        Square = (SQUARE) ,                          // 0x10000
		Triangle = (0x20000)
    };

    // BCSymbols are Yellow by default. 
    // thinBunched implies do not draw arrows when points are too close to each other
    // use with caution...It does not check the direction of the arrow to skip

    gruBCSymbol(BCTYPE type = FixedTrans);
    gruBCSymbol(const g3dRay&, BCTYPE type = FixedTrans,
        bool useHighlightColor = false);
    gruBCSymbol(const g3dPoint&, const g3dVector&, BCTYPE type = FixedTrans,
        bool useHighlightColor = false, bool flip = false);
    gruBCSymbol(const g3dPoint&, const g3dVector&, const g3dVector&,
        BCTYPE type = FixedTrans, bool useHighlightColor = false,
        bool flip1 = false, bool flip2 = false);
    gruBCSymbol(const g3dPoint&, const float, BCTYPE type = Square,
        bool useHighlightColor = false);
    gruBCSymbol(const g3dListPoint&, const g3dListVector&, BCTYPE type = FixedTrans,
        bool useHighlightColor = false, bool thinBunched = true);
    gruBCSymbol(const g3dListPoint&, const g3dListVector&, const g3dListVector&,
        BCTYPE type = FixedTrans, bool useHighlightColor = false, bool thinBunched = true);
    gruBCSymbol(const g3dListPoint&, const float, BCTYPE type = Square,
        bool useHighlightColor = false);



    ~gruBCSymbol();

    virtual gruSymbol* Copy() const;



    /////////////////////////
    // Add methods
    void Add(const g3dPoint&);
    void Add(const g3dPoint&, const g3dVector&);
    void Add(const g3dPoint&, const g3dVector&, const g3dVector&);

    /////////////////////////
    // Draw methods: 
    void DrawWire(gdrRenderer&, bool viewDynamics) const;

    void SetThinBunched(bool in);

    int GetType() { int i = (int)bcType; return i; }
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    void SetType(int, bool useHighlightColor = false);

    BCTYPE bcType; // 56, 14
    float dimension; // 60, 15
    gruArrowGlyph primaryArrow; // 64
    gruArrowGlyph secondaryArrow; // 216
    bool m_thinBunched; // 368
};


class gruBCSymbolColor : public omiSingleton<gruBCSymbolColor>
{
    friend class omiSingleton<gruBCSymbolColor>;

public:

    ~gruBCSymbolColor();

    const g3dColor& HighlightColor() const { return highlightColor; }

    const g3dColor& DisplacementColor() const { return displColor; }
    const g3dColor& RotationColor() const { return rotationColor; }
    const g3dColor& VelocityColor() const { return velColor; }
    const g3dColor& AngVelocityColor() const { return angVelColor; }
    const g3dColor& AccelerationColor() const { return acclColor; }
    const g3dColor& AngAccelerationColor() const { return angAcclColor; }
    const g3dColor& MagneticVPColor() const { return magneticVPColor; }
    const g3dColor& TemperatureColor() const { return temperatureColor; }
    const g3dColor& RetainedNodalDOFsColor() const { return retainedNodalDOFsColor; }

private:
    gruBCSymbolColor();

    g3dColor highlightColor; // 0
    g3dColor displColor; // 16
    g3dColor rotationColor; // 32
    g3dColor velColor; // 48
    g3dColor angVelColor; // 64
    g3dColor acclColor; // 80
    g3dColor angAcclColor; // 96
    g3dColor magneticVPColor; // 112
    g3dColor temperatureColor; // 128
    g3dColor retainedNodalDOFsColor; // 144
};


#endif  // #ifdef gruBCSymbol_h