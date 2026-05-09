/* -*- mode: c++ -*- */
#ifndef gruInteractionSymbol_h
#define gruInteractionSymbol_h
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

class gruInteractionSymbol : public gruSymbol
{
public:

    gruInteractionSymbol(const g3dPoint& p,
        float len,
        const g3dColor& color);

    gruInteractionSymbol(const g3dListPoint& p,
        float len,
        const g3dColor& color);

    ~gruInteractionSymbol();

    virtual gruSymbol* Copy() const;

    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float dimension;
};

#endif  // #ifdef gruInteractionSymbol_h