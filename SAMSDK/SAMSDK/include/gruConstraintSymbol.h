/* -*- mode: c++ -*- */
#ifndef gruConstraintSymbol_h
#define gruConstraintSymbol_h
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

class gruConstraintSymbol : public gruSymbol
{
public:

    gruConstraintSymbol(
        const g3dPoint& p,
        float len,
        const g3dColor& color
    );

    gruConstraintSymbol(
        const g3dListPoint& p,
        float len,
        const g3dColor& color
    );

    virtual ~gruConstraintSymbol();

    virtual gruSymbol* Copy() const;

    /////////////////////////
    // Draw methods: 
    void DrawWire(gdrRenderer&, bool viewDynamics) const;

    void SetDimension(float dim) { dimension = dim; }
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float dimension; // 56, 14
};

#endif  // #ifdef gruConstraintSymbol_h