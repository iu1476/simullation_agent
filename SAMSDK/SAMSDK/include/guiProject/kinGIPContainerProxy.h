/* -*- mode: c++ -*- */
#ifndef kinGIPContainerProxy_h
#define kinGIPContainerProxy_h

///////////////////////////////////////////////////////////////////////////////
//
// File Name: kinGIPContainerProxy.h
// 
// Description:  Proxy for interaction property container
//

// Includes

// Begin Local Includes

#include <qryGDictProxy.h>
#include <kinGInteractionPropertyProxy.h>
//#include <kinCInteractionProperty.h>
#include <qryGContext.h>
  
// Forward declarations

// Class definition

class kinGIPContainerProxy : public qryGDictProxy
{
  public:

    kinGIPContainerProxy(typTypeTag filter = 0);
    kinGIPContainerProxy(const qryGContext& context, typTypeTag filter = 0);

    //virtual cowListString Keys();  // Filtered list of names

    kinGInteractionPropertyProxy* 
	GetInteractionProperty(const QString&) const;

    virtual QString CopyConstructorCmd() const;
  
  private:

    typTypeTag filter;  // If non-zero, return only the names of interaction 
                         // properties which have the indicated type tags
};

#endif  // #ifdef kinGIPContainerProxy_h
