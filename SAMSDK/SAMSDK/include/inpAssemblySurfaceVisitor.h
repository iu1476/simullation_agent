/*   -*- mode: c++ -*-   */
#ifndef inpAssemblySurfaceVisitor_h
#define inpAssemblySurfaceVisitor_h

#include <inpSurfaceVisitor.h>

// Class definition

class inpAssemblySurfaceVisitor : public inpSurfaceVisitor
{
public:

    inpAssemblySurfaceVisitor(const inpMSetMap& elsets,
        const inpMSetMap& nsets,
        const inpElementMap& elementMap,
        const inpCoordMap& coordMap,
        const inpMSurfaceMap& partSurfaces);
    ~inpAssemblySurfaceVisitor();

protected:

    virtual void VisitAnalyticalSurface(inpKeyword&);
    virtual void VisitInstance(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceDefinition(inpKeyword&);

    inpMSurfaceMap partSurfaces;

private:

};

#endif /* inpAssemblySurfaceVisitor_h */