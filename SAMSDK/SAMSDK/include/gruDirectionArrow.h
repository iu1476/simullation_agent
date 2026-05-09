/* -*- mode: c++ -*- */
#ifndef gruDirectionArrow_h
#define gruDirectionArrow_h

// begin local includes

#include <gruArrow.h>

//
// Class definition
//

class gruDirectionArrow : public gruArrow
{
public:

    gruDirectionArrow();
    gruDirectionArrow(const g3dRay&);
    gruDirectionArrow(const g3dPoint&, const g3dVector&);
    ~gruDirectionArrow();

    virtual gruArrow* Copy() const;

    /////////////////////////
    // Draw methods
    virtual void Draw(gdrRenderer& r) const;
    void DrawWire(gdrRenderer& r, bool) const { Draw(r); }
    void DrawWireStd(gdrRenderer& r)       const { Draw(r); }
    void DrawFill(gdrRenderer& r)       const { Draw(r); }
    void DrawFillStd(gdrRenderer& r)       const { Draw(r); }
};

#endif  // #ifdef gruDirectionArrow_h