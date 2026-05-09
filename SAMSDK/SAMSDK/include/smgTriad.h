/* -*- mode: c++ -*- */
#ifndef smgTriad_h
#define smgTriad_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes

#include <sesCTriadOptions.h>

//
// Forward declarations
//

class gdrRenderer;
class g3dCamera;

//
// Class definition
//


class smgTriad : public sesCTriadOptions
{
public:
    smgTriad() {}
    smgTriad(const smgTriad& o) : sesCTriadOptions(o) {}
    smgTriad(const sesCTriadOptions& o) : sesCTriadOptions(o) {}

    // Draw methods
    void DrawWire(gdrRenderer& r, g3dCamera& c) const
    {
        Draw(r, c, true);
    }

    void DrawFill(gdrRenderer& r, g3dCamera& c) const
    {
        Draw(r, c, false);
    }

    // The 'false' value passed to internal Draw should really come
    // from sesC_TriadOptions.
    void Draw(gdrRenderer& r, g3dCamera& c) const
    {
        Draw(r, c, false);
    }

private:

    void Draw(gdrRenderer&, g3dCamera&, bool bDrawWire) const;
};

#endif  // #ifdef smgTriad_h