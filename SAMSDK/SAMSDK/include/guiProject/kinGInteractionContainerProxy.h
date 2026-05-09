/* -*- mode: c++ -*- */
#ifndef kinGInteractionContainerProxy_h
#define kinGInteractionContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinGInteractionContainerProxy.h
// 
// Description:  Proxy for interaction container
//

// Includes

// Begin Local Includes

#include <qryGInclusiveDictProxy.h>
#include <kinGInteractionProxy.h>
 
// Forward declarations

// Class definition

class kinGInteractionContainerProxy : public qryGInclusiveDictProxy
{
  public:

    kinGInteractionContainerProxy(typTypeTag tag=0); // uses current model and current step
    kinGInteractionContainerProxy(const qryGContext& context, typTypeTag tag=0);

    kinGInteractionProxy* GetInteraction(const QString&) const;

    //virtual cowListString Keys();  // Filtered list of names
private:

    typTypeTag filter;  // If non-zero, return only the names of interaction 
                         // which have the indicated type tags
};

#endif  // #ifdef kinGInteractionContainerProxy_h
