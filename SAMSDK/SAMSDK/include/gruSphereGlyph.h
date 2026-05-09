#ifndef gruSphereGlyph_h
#define gruSphereGlyph_h
//
// Includes
//

// begin local includes

#include <gruSphere.h>


//
// Class definition
//

class gruSphereGlyph : public gruSphere
{
public:

    gruSphereGlyph();
    gruSphereGlyph(const g3dPoint&, float);
    gruSphereGlyph(const g3dListPoint&, float);
    virtual ~gruSphereGlyph();

    virtual gruSphere* Copy() const;

    /////////////////////////
    // Draw methods
    virtual void DrawWire(gdrRenderer&, bool bViewDynamics = false,
        bool bTestVisible = true) const;
    virtual void DrawStdWire(gdrRenderer&, bool bViewDynamics = false,
        bool bTestVisible = true) const;

    // SphereGlyph Customization methods
    void SetPrimaryColor(const g3dColor& c) { SetColor(c); }

    /////////////////////////
    // Symbol Retrieval methods: 
    float       GetDimension()    const { return GetRadius(); }
    const g3dColor& GetPrimaryColor() const { return GetColor(); }
};

#endif  // #ifdef gruSphereGlyph_h