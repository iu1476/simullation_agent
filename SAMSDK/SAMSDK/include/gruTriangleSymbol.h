/* -*- mode: c++ -*- */
#ifndef gruTriangleSymbol_h
#define gruTriangleSymbol_h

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

class gruTriangleSymbol : public gruSymbol
{
public:

    gruTriangleSymbol(const g3dPoint& p, float len, const g3dColor& c);
    gruTriangleSymbol(const g3dListPoint& p, float len, const g3dColor& c);

    ~gruTriangleSymbol();

    virtual gruSymbol* Copy() const;

    void DrawWire(gdrRenderer&, bool viewDynamics) const;
    virtual void SetPrimaryColor(const g3dColor& c);

private:

    float dimension;
};

#endif