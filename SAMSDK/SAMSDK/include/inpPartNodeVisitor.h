/*   -*- mode: c++ -*-   */
#ifndef inpPartNodeVisitor_h
#define inpPartNodeVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpPartNodeVisitor
//
// Description:  Keyword visitor class used to accumulate node labels and 
//               coordinates.  May be called for any keyword in the input file.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpNodeVisitor.h>

// Class definition

class inpPartNodeVisitor : public inpNodeVisitor
{
public:

    inpPartNodeVisitor();
    inpPartNodeVisitor(const inpElementMap& elementMap, const inpMSetMap& elsetMap);
    virtual ~inpPartNodeVisitor();

    virtual void Visit(inpKeyword&);
    virtual void VisitPart(inpKeyword&);

protected:
    void VisitNcopy(inpKeyword&);
    void VisitNfill(inpKeyword&);
    void VisitNgen(inpKeyword&);
    void VisitNmap(inpKeyword&);
    void VisitNode(inpKeyword&);
    void VisitNset(inpKeyword&);
    void VisitSystem(inpKeyword&);
};

#endif /* inpVisitor_h */
