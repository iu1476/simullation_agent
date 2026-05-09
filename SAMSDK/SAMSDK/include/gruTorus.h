/* -*- mode: c++ -*- */
#ifndef gruTorus_h
#define gruTorus_h

#ifdef InterfacePragma
#pragma interface
#endif

//
// Includes
//

// begin local includes


//
// Forward declarations
//

class g3dPoint;
class g3dVector;
class gdrRenderer;

//
// Class definition
//


class gruTorus
{
public:

    gruTorus(float centralRadius = 1.0,
        float crossRadius = 0.5,
        int centralDensity = 60,
        int radialDensity = 20);
    ~gruTorus();

    void DrawFill(gdrRenderer&) const;
    void DrawWire(gdrRenderer&) const;

private:

    void GenCrossSection();

    float       r0;
    float       r1;
    int        n0;
    int        n1;

    g3dPoint* vert;
    g3dVector* norm;


    ////////////////////
    // Hidden
    gruTorus(const gruTorus&);
    gruTorus& operator=(const gruTorus&);
    int operator==(const gruTorus&) const;
    int operator!=(const gruTorus&) const;
};

#endif  // #ifdef gruTorus_h