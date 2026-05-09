/*   -*- mode: c++ -*-   */
#ifndef inpFakePartSurfaceVisitor_h
#define inpFakePartSurfaceVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartSurfaceVisitor
//
// Description:  Correct surface names for old style input files.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpSurfaceFixupVisitor.h>

// Class definition

class inpFakePartSurfaceVisitor : public inpSurfaceFixupVisitor
{
public:

    inpFakePartSurfaceVisitor();
    virtual ~inpFakePartSurfaceVisitor();

    virtual void VisitRigidBody(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitSurface(inpKeyword&);

protected:

    virtual QString FixupSurfaceName(const QString& data,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName) const;

    cowListString surfaceNames; // Value of "NAME" parameter on *RIGID SURFACE
};

#endif /* inpVisitor_h */