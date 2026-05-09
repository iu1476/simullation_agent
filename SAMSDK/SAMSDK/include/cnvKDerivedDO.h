/* -*- mode: c++ -*- */
#ifndef cnvKDerivedDO_h
#define cnvKDerivedDO_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Begin Local Includes
//

#include <smgCanvasDO.h>

//
// Forward delcarations
//
class cnvKDerivedDO;
class cnvKPostStk;
class gdrRenderer;

//
// Class definition
//

class cnvKDerivedDO : public smgCanvasDO
{
public:
    // Constructors, Destructor
    cnvKDerivedDO(int _vp, const cnvKPostStk&, float xres, float yres);
    ~cnvKDerivedDO();

    virtual void Draw(gdrRenderer&) const;

private:

    int                 vp; // 8, 2
    const cnvKPostStk& postStk; // 16, 4
    float              xres; // 24, 6 x resolution of screen
    float              yres; // 28, 7 y resolution of screen
};

#endif  // #ifdef cnvKDerivedDO_h