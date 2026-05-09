/* -*- mode: c++ -*- */
#ifndef smgCanvasDO_h
#define smgCanvasDO_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//


// begin local includes
#include <medCanvasDO.h>


//
// Forward declarations
//

//
// Class definition
//


class smgCanvasDO : public medCanvasDO
{
public:

    smgCanvasDO();
    virtual ~smgCanvasDO();

    virtual void Draw(gdrRenderer&) const;

private:

    //////////////////////////
    // Hidden
    smgCanvasDO(const smgCanvasDO&);
    smgCanvasDO& operator=(const smgCanvasDO&);
    int operator==(const smgCanvasDO&) const;
    int operator!=(const smgCanvasDO&) const;
};

#endif  // #ifdef smgCanvasDO_h