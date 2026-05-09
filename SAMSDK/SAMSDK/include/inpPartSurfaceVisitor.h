/*   -*- mode: c++ -*-   */
#ifndef inpPartSurfaceVisitor_h
#define inpPartSurfaceVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpPartSurfaceVisitor
//
// Description: 
//

// Includes

// Forward declarations

// Begin local includes

#include <inpSurfaceVisitor.h>

// Class definition

class inpPartSurfaceVisitor : public inpSurfaceVisitor
{
public:

    inpPartSurfaceVisitor(const inpMSetMap& elsets,
        const inpMSetMap& nsets,
        const inpElementMap& elementMap,
        const inpCoordMap& coordMap);
    ~inpPartSurfaceVisitor();

protected:

    virtual void VisitAnalyticalSurface(inpKeyword&);
    virtual void VisitSurfaceDefinition(inpKeyword&);
    virtual void VisitRigidSurface(inpKeyword&);
};

#endif /* inpPartSurfaceVisitor_h */
