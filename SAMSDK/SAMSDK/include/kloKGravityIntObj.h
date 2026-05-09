/* -*- mode: c++ -*- */
#ifndef kloKGravityIntObj_h
#define kloKGravityIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKGravityIntObj.h
//
// Description:  Gravity interface object.
//

// Includes

// Begin Local Includes
#include <kloKVectorIntObj.h>
#include <kloCGravity.h>

// Forward declarations

// Class definition

class kloKGravityIntObj: public kloKVectorIntObj
{
public:
    kloKGravityIntObj();
    kloKGravityIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

     // Methods
    virtual void ReadRegion(omuArguments& args,
			    const QString &modelName,
			    kloCLoad& load);

    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                        kloCLoad & load,kloCLoadState & state,bool beingCreated, const QString& modName);

    static const char *TypeName(void){ return kloCGravity::constructorCmd(); }
    virtual void KernelAssertValid( basNewModelShortcut, const kloCLoad& );

private:
    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKGravityStateIntObj: public kloKVectorStateIntObj
{
public:

    kloKGravityStateIntObj(const kloKLoadShortcut&, const QString& stepName);
    virtual omuPrimitive* Copy() const;
    static const char *TypeName(void)
        { return kloCGravityState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif  // #ifdef kloKGravityIntObj_h
