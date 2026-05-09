/*   -*- mode: c++ -*-   */
#ifndef inpAssemblyElementVisitor_h
#define inpAssemblyElementVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpAssemblyElementVisitor
//
// Description:  Keyword visitor class used to accumulate element labels and 
//               coordinates.  May be called for any keyword in the input file.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpElementVisitor.h>

// Class definition

class inpAssemblyElementVisitor : public inpElementVisitor
{
public:

    inpAssemblyElementVisitor(bool processConnectivities = true);
    inpAssemblyElementVisitor(const inpElementMap&,
        const inpMSetMap& partSets,
        bool processConnectivities = true);
    virtual ~inpAssemblyElementVisitor();

    virtual void Visit(inpKeyword&);
    virtual void VisitInstance(inpKeyword&);
    virtual void VisitElement(inpKeyword&);
    virtual void VisitElset(inpKeyword&);

protected:

    virtual bool IsValidInstanceName(const QString& name) const;

    // Members

    inpElementMap partElementMap;
    inpMSetMap partSets;
};

#endif /* inpAssemblyElementVisitor_h */