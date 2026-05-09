/* -*- mode: c++ -*- */
#ifndef gruSquareSymbol_h
#define gruSquareSymbol_h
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

class gruSquareSymbol : public gruSymbol
{
public:

    gruSquareSymbol(const g3dPoint& p,
        float len,
        const g3dColor& color);

    gruSquareSymbol(const g3dListPoint& p,
        float len,
        const g3dColor& color);

    ~gruSquareSymbol();

    virtual gruSymbol* Copy() const;

    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float dimension; // 56, 14
};

#endif  // #ifdef gruSquareSymbol_h