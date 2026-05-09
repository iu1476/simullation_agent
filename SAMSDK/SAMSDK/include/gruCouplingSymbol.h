/* -*- mode: c++ -*- */
#ifndef gruCouplingSymbol_h
#define gruCouplingSymbol_h

//
// Includes
//

// begin local includes

#include <gruSymbol.h>

//
// Forward declarations
//

class gdrRenderer;


//
// Class definitions
//

class gruCouplingSymbol : public gruSymbol
{
public:

    gruCouplingSymbol(
        const g3dListPoint& points,
        const g3dColor& color
    );

    gruCouplingSymbol(const gruCouplingSymbol&);
    ~gruCouplingSymbol();

    virtual gruSymbol* Copy() const;

    void DrawWire(gdrRenderer&, bool viewDynamics) const;

    virtual void SetPrimaryColor(const g3dColor& c);

private:

    int m_nNumLines; // 56, 14
    float* m_pPoints; // 64, 8 length is nNumLines * 2 * 3
    //  (2 points per line and 3 values per point)
};

#endif  // #ifdef gruCouplingSymbol_h