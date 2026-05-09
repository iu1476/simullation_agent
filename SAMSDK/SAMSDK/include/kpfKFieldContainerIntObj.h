/* -*- mode: c++ -*- */
#ifndef kpfKFieldContainerIntObj_h
#define kpfKFieldContainerIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kpfKFieldContainerIntObj.h
//
// Description: Pre-defined field container interface object class.
//

// Includes

// Begin Local Includes

#include <kpfKFieldContainerIntObjImpl.h>
#include <kpfKFieldShortcut.h>

// Forward declarations 
class QString;
class basMdb;

// Class definition

class kpfKFieldContainerIntObj : public kpfKFieldContainerIntObjImpl
{

public:
    kpfKFieldContainerIntObj(const kpfKFieldContainerInModelShortcut&);

    kpfKFieldContainerIntObj(const kpfKFieldContainerInModelShortcut&,
			      const QString& stateStepName);
    virtual ~kpfKFieldContainerIntObj(){}

    virtual omuPrimitive* Copy() const;    

    virtual void RemoveHook(basMdb& mdb, const QString& key);

};

#endif  // #ifdef kpfKFieldContainerIntObj_h


