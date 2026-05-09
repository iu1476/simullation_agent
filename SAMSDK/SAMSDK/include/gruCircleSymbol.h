/* -*- mode: c++ -*- */
#ifndef gruCircleSymbol_h
#define gruCircleSymbol_h

//
// Includes
//

//
// Begin local includes
//

#include <gruSymbol.h>


//
// Forward declarations
//

class gdrRenderer;


//
// Class definitions
//

class gruCircleSymbol : public gruSymbol
{
public:

    gruCircleSymbol(const g3dPoint& p, float len, const g3dColor& color);
    gruCircleSymbol(const g3dListPoint& p, float len, const g3dColor& color);

    ~gruCircleSymbol();

    virtual gruSymbol* Copy() const;

    // Draw methods:
    void DrawWire(gdrRenderer&, bool viewDynamics) const;

    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float  dimension;
};

#endif