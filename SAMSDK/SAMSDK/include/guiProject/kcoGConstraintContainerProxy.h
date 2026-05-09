/* -*- mode: c++ -*- */
#ifndef kcoGConstraintContainerProxy_h
#define kcoGConstraintContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kcoGConstraintContainerProxy.h
// 
// Description:  Proxy for Constraint container
//

// Includes

// Begin Local Includes

#include <qryGDictProxy.h>
#include <kcoGConstraintProxy.h>
#include <qryGContext.h>
  
// Forward declarations

// Class definition

class kcoGConstraintContainerProxy : public qryGDictProxy
{
  public:

    kcoGConstraintContainerProxy(typTypeTag filter = 0);
    kcoGConstraintContainerProxy(const qryGContext& context, typTypeTag filter = 0);

    //virtual cowListString Keys();  // Filtered list of names
    //cowListString TieKeys(bool returnTies=true);  // Returns all Tie keys regardless of filter

    kcoGConstraintProxy* GetConstraint(const QString&) const;

  private:

    typTypeTag filter;  // If non-zero, return only the names constraints 
                         // which have the indicated type tags
};

#endif  // #ifdef kcoGConstraintContainerProxy_h
