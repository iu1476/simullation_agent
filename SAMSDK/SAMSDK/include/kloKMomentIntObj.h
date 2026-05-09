/* -*- mode: c++ -*- */
#ifndef kloKMomentIntObj_h
#define kloKMomentIntObj_h

///////////////////////////////////////////////////////////////////////////////
//
// Name: kloKMomentIntObj.h
//
// Description:  Moment interface object.
//

// Includes

// Begin Local Includes
#include <kloKVectorIntObj.h>
#include <kloCMoment.h>

// Forward declarations

// Class definition

class kloKMomentIntObj: public kloKVectorIntObj
{
public:
    kloKMomentIntObj();
    kloKMomentIntObj(const kloKLoadShortcut&);

    virtual omuPrimitive* Copy() const;

    // Methods
    virtual void ReadNonPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad &Load, kloCLoadState &state,bool beingCreated, const QString& modName);
    virtual void ReadPropagatingParametersFromArgs(omuArguments &args,
                    kloCLoad &Load, kloCLoadState &state,bool beingCreated);

    void ReadDatumCsys( omuArguments&, basMdb&, const QString&,
			dtmCDatumRef&, bool beingCreated);

    // Members
    omuPrimitive* GetLocalCoordinates() const;
    static const char *TypeName(void) { return kloCMoment::constructorCmd(); }

private:

    void SetMethodsMembers();
    static omuInterfaceObj::methodTable methods[];
    static omuInterfaceObj::memberTable members[];
};

class kloKMomentStateIntObj: public kloKVectorStateIntObj
{
public:
    kloKMomentStateIntObj(const kloKLoadShortcut&,
			      const QString& stepName);

    virtual omuPrimitive* Copy() const;

    static const char *TypeName(void)
        { return kloCMomentState::pythonTypeName(); }

protected:
    virtual void SetVectorStateMethodsMembers();

private:
    void SetStateMethodsMembers();

    static omuInterfaceObj::methodTable stateMethods[];
    static omuInterfaceObj::memberTable stateMembers[];
};

#endif  // #ifdef kloKMomentIntObj_h
