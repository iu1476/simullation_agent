/* -*- mode: c++ -*- */
#ifndef kloKShellEdgeLoadIntObj_h
#define kloKShellEdgeLoadIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKShellEdgeLoadIntObj.h
//
// Description:  ShellEdgeLoad interface object.
//

// Includes

// Begin Local Includes
#include <kloKTractionIntObj.h>
#include <kloCShellEdgeLoad.h>

// Forward declarations

// Class definition

class kloKShellEdgeLoadIntObj: public kloKTractionIntObj
{
public:
    kloKShellEdgeLoadIntObj();
    kloKShellEdgeLoadIntObj(const kloKLoadShortcut& );

    virtual omuPrimitive* Copy() const;

    // Hooks from the base class
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load, kloCLoadState & state,bool beingCreated);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad & load,kloCLoadState & state, bool beingCreated, const QString& modName);

    virtual void KernelAssertValid( basNewModelShortcut, const kloCLoad& );

    // Members
    omuPrimitive* GetTraction() const;

    static const char *TypeName(void) { return kloCShellEdgeLoad::constructorCmd(); }
};

class kloKShellEdgeLoadStateIntObj: public kloKTractionStateIntObj
{
public:
    kloKShellEdgeLoadStateIntObj(const kloKLoadShortcut&, const QString& stepName);

    virtual omuPrimitive* Copy() const;

    // Members

    static const char *TypeName(void)
        { return kloCShellEdgeLoadState::pythonTypeName(); }
};

#endif
/* #ifdef kloKShellEdgeLoadIntObj_h */


