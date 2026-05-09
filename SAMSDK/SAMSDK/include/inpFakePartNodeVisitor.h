/*   -*- mode: c++ -*-   */
#ifndef inpFakePartNodeVisitor_h
#define inpFakePartNodeVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartNodeVisitor
//
// Description:  Keyword visitor class used to accumulate node labels and 
//               coordinates.  May be called for any keyword in the input file.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpNodeVisitor.h>

// Class definition

class inpFakePartNodeVisitor : public inpNodeVisitor
{
public:

    inpFakePartNodeVisitor(const bool isSymModelGen = false,
        bool processCoordinates = true,
        bool extractStepLevelStuff = false);
    inpFakePartNodeVisitor(const inpElementMap& elementMap,
        const inpMSetMap& elsetMap,
        const inpMSetMap& inheritedNsets,
        const bool isSymModelGen = false,
        bool processCoordinates = true,
        bool extractStepLevelStuff = false,
        bool isNonPureRestartJob = false);

    virtual ~inpFakePartNodeVisitor();

protected:

    virtual void VisitNset(inpKeyword&);
    virtual void VisitStep(inpKeyword&);
    virtual void VisitEndStep(inpKeyword&);
    virtual bool IsValidInstanceName(const QString& name) const;

    // Members

    bool isSymModelGen; // 976

private:

    bool extractStepLevelStuff; // 977
    bool isNonPureRestartJob; // 978
    int stepCounter; // 980
};

#endif /* inpFakePartNodeVisitor_h */