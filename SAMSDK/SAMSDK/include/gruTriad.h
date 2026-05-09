/* -*- mode: c++ -*- */
#ifndef gruTriad_h
#define gruTriad_h

//
// Includes
//

// begin local includes

#include <g3dPoint.h>
#include <g3dVector.h>
#include <QString>
//
// Forward declarations
//

class gdrRenderer;

//
// Class definition
//


class gruTriad
{
public:

    gruTriad(g3dPoint origin,
        g3dVector Xaxis,
        g3dVector Yaxis,
        g3dVector Zaxis);


    ~gruTriad();
    virtual gruTriad* Copy() const;

    /////////////////////////
    // Display options
    void SetAxisLength(float len) { _axisLength = len; };
    void SetLabels(QString labels) { _labels = labels; };
    void SetFonts();

    /////////////////////////
    // Draw methods
    virtual void DrawLines(gdrRenderer&, int axisNumber);
    virtual void DrawLines(gdrRenderer&);
    virtual void DrawLabels(gdrRenderer&, int axisNumber);
    virtual void DrawLabels(gdrRenderer&);

    const g3dPoint& Origin() const { return _origin; }

protected:

    g3dPoint _origin;
    g3dVector _xaxis;
    g3dVector _yaxis;
    g3dVector _zaxis;
    float _axisLength;

    QString _fontx;
    QString _fonty;
    QString _fontz;
    QString _labels;
};

#endif  // #ifdef gruTriad_h