/*   -*- mode: c++ -*-   */
#ifndef inpScopedNameSurfaceVisitor_h
#define inpScopedNameSurfaceVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpScopedNameSurfaceVisitor
//
// Description:  Remove assembly name from surfaces' fully-scoped names
//

// Includes

// Forward declarations

// Begin local includes

#include <inpSurfaceFixupVisitor.h>

// Class definition

class inpScopedNameSurfaceVisitor : public inpSurfaceFixupVisitor
{
public:

    inpScopedNameSurfaceVisitor(const inpMSurfaceMap& surfaces,
        const QString theAssemblyName,
        bool isRestartJob = false);
    virtual ~inpScopedNameSurfaceVisitor();

protected:

    virtual void VisitSurface(inpKeyword&);
    virtual void VisitSurfaceDefinition(inpKeyword&);
    virtual QString FixupSurfaceName(const QString& data,
        const QString& assemblyName,
        const QString& instanceName,
        const QString& partName) const;

    // Members

    QString assemblyName; // 224; 232
    bool isRestartJob; // 240
};

#endif /* inpVisitor_h */