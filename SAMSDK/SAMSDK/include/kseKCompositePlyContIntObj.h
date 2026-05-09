/* -*- mode: c++ -*- */
#ifndef kseKCompositePlyContainerIntObj_h
#define kseKCompositePlyContainerIntObj_h

// Name: kseKCompositePlyContainerIntObj.h
// Description: Connector BehaviorOption container interface object base class.

// Includes

// Begin Local Includes
#include <kutEOContainerIntObj.h>
#include <ptoCCompositePlyCont.h>

// Forward declarations

// Class definition
KUTEO_GENERIC_CONTAINER_INT_OBJ_DECL(int, ptoCCompositePlyContainer, kseKCompositePlyContainerIntObjImpl);

class kseKCompositePlyContainerIntObj : public kseKCompositePlyContainerIntObjImpl
{
public:
    kseKCompositePlyContainerIntObj(const basShortcut<ptoCCompositePlyContainer>&);
    virtual omuPrimitive* Copy() const;
    virtual omuPrimitive* GetIntObj(const int& index) const;
};

#endif  // #ifdef kseKCompositePlyContainerIntObj_h