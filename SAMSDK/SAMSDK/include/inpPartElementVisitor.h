/*   -*- mode: c++ -*-   */
#ifndef inpPartElementVisitor_h
#define inpPartElementVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpPartElementVisitor
//
// Description:  Keyword visitor class used to accumulate element labels and 
//               connectivity within a part.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpElementVisitor.h>

// Class definition

class inpPartElementVisitor : public inpElementVisitor
{
public:

    inpPartElementVisitor();
    virtual ~inpPartElementVisitor();

    virtual void Visit(inpKeyword&);
    virtual void VisitPart(inpKeyword&);

protected:

    void VisitElcopy(inpKeyword&);
    void VisitElgen(inpKeyword&);
    void VisitElement(inpKeyword&);
    void VisitElset(inpKeyword&);
};

#endif /* inpVisitor_h */