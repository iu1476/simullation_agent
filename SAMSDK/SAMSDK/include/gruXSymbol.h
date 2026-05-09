/* -*- mode: c++ -*- */
#ifndef gruXSymbol_h
#define gruXSymbol_h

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

class gruXSymbol : public gruSymbol
{
public:

    gruXSymbol(const g3dPoint& p,
        float len,
        const g3dColor& color);

    gruXSymbol(const g3dListPoint& p,
        float len,
        const g3dColor& color);

    ~gruXSymbol();

    virtual gruSymbol* Copy() const;

    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float dimension; // 56, 14
};

#endif  // #ifdef gruXSymbol_h