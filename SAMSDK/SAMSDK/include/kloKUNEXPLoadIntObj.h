/* -*- mode: c++ -*- */
#ifndef kloKUNEXPLoadIntObj_h
#define kloKUNEXPLoadIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKUNEXPLoadIntObj.h
//
// Description:  Moment interface object.
//

// Includes

// Begin Local Includes
#include <kloKVectorIntObj.h>
#include <kloCUNEXPLoad.h>

// Forward declarations

// Class definition

class kloKUNEXPLoadIntObj: public kloKVectorIntObj
{
public:
    kloKUNEXPLoadIntObj();
    kloKUNEXPLoadIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad &Load, kloCLoadState &state,bool beingCreated, const QString& modName);
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad &Load, kloCLoadState &state,bool beingCreated);

    static const char *TypeName(void) { return kloCUNEXPLoad::constructorCmd(); }

    omuPrimitive* SetParameters(omuArguments& args);

    // Members
    omuPrimitive* GetSystem() const;
    omuPrimitive* GetModelDraft() const;
    omuPrimitive* GetDosage() const;
    omuPrimitive* GetX() const;
    omuPrimitive* GetY() const;
    omuPrimitive* GetZ() const;
    omuPrimitive* GetDepth() const;
    omuPrimitive* GetReflectionCoefficient() const;
    omuPrimitive* GetConsider() const;

private:

    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKUNEXPLoadStateIntObj: public kloKVectorStateIntObj
{
public:
    kloKUNEXPLoadStateIntObj(const kloKLoadShortcut&,
			      const QString& stepName);

    virtual omuPrimitive* Copy() const;

    static const char *TypeName(void)
        { return kloCUNEXPLoadState::pythonTypeName(); }

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif  // #ifdef kloKUNEXPLoadIntObj_h
