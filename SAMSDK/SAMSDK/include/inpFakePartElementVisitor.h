/*   -*- mode: c++ -*-   */
#ifndef inpFakePartElementVisitor_h
#define inpFakePartElementVisitor_h

///////////////////////////////////////////////////////////////////////////////
//
// Class: inpFakePartElementVisitor
//
// Description:  Keyword visitor class used to accumulate element labels and 
//               connectivity within a part.
//

// Includes

// Forward declarations

// Begin local includes

#include <inpElementVisitor.h>

// Class definition

class inpFakePartElementVisitor : public inpElementVisitor
{
public:

    inpFakePartElementVisitor(const inpMSetMap& inheritedElsets,
        bool processConnectivities = true);
    virtual ~inpFakePartElementVisitor();
};

#endif /* inpVisitor_h */
