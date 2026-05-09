/*   -*- mode: c++ -*-   */
#ifndef inpAssemblyNodeVisitor_h
#define inpAssemblyNodeVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpAssemblyNodeVisitor
//
// Description:  Keyword visitor class used to accumulate node labels and 
//               coordinates.  May be called for any keyword in the input file.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpNodeVisitor.h>

// Class definition

class inpAssemblyNodeVisitor : public inpNodeVisitor
{
public:

    inpAssemblyNodeVisitor(const bool isSymModelGen = false,
        bool processCoordinates = true);
    inpAssemblyNodeVisitor(const inpElementMap&, const inpMSetMap& elsets,
        const inpCoordMap&, const inpMSetMap& partSets,
        const inpMSetMap& inheritedNsets,
        const bool isSymModelGen = false,
        bool processCoordinates = true);
    virtual ~inpAssemblyNodeVisitor();

    virtual void Visit(inpKeyword&);

protected:

    virtual void VisitInstance(inpKeyword&);
    virtual void VisitEndInstance(inpKeyword&);
    virtual void VisitStep(inpKeyword&);
    virtual void VisitEndStep(inpKeyword&);
    virtual void VisitNset(inpKeyword&);
    virtual bool IsValidInstanceName(const QString& name) const;

    // Members

    inpCoordMap partCoordMap;
    inpMSetMap partSets;

private:

    int stepCounter;
    bool isSymModelGen;
    bool isRestartJob;
    inpMSetMap inheritedNsets;
};

#endif /* inpVisitor_h */
