/* -*- mode: c++ -*- */
#ifndef gruStaticTriad_h
#define gruStaticTriad_h


//
// Includes
//

// begin local includes

#include <gruTriad.h>
#include <g3dPoint.h>
#include <g3dVector.h>

//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gruStaticTriad : public gruTriad
{
public:

    gruStaticTriad(g3dPoint origin,
        g3dVector Xaxis,
        g3dVector Yaxis,
        g3dVector Zaxis,
        float relAxisLength);

    ~gruStaticTriad();
    virtual gruTriad* Copy() const;

    /////////////////////////
    // Draw methods
    virtual void DrawLines(gdrRenderer&);
    virtual void DrawLines(gdrRenderer&, int axisNumber);

    virtual void DrawLabels(gdrRenderer&);
    virtual void DrawLabels(gdrRenderer&, int axisNumber);

private:
    void CalculateAxisLength(gdrRenderer&);
    float _relAxisLength;
};

#endif  // #ifdef gruStaticTriad_h